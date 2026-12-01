// Shoot Them Up Game, All Rights Reserved.


#include "Player/STUBaseCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Components/STUHealthComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/STUCharacterMovementComponent.h"
#include "Engine/DamageEvents.h"
#include "GameFramework/Controller.h"
#include "Weapon/STUBaseWeapon.h"

DEFINE_LOG_CATEGORY_STATIC(LogBaseCharacter, All, All);
//tworzymy własną kategorię logów które używamy zamiast LogTemp

// Sets default values
ASTUBaseCharacter::ASTUBaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//S3 L24
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>("SpringArmComponent");
	//tworzenie komponentu ramienia sprężynującego
	SpringArmComp->SetupAttachment(RootComponent);
	//przypinamy komponent SpringArm do głównego konponentu
	//S3 L25 L26
	SpringArmComp->bUsePawnControlRotation = true;
	//ustawiamy aby SpringArm używał rotacji kontrolera gracza czyli aby kamera obracała się wraz z graczem czyli w obu osiach. Można to ustawić równiż w BP w edytorze
	//S5 L44
	SpringArmComp->SocketOffset = FVector(0.0f, 100.0f, 120.0f);
	//ustawiamy przesunięcie kamery względem postaci

	//S3 L24
	CameraComp = CreateDefaultSubobject<UCameraComponent>("CameraComponent");
	//tworzymy komponent kamery
	CameraComp->SetupAttachment(SpringArmComp); 
	//przypinamy komponent kamery do komponentu ramienia sprężystego

	//S4 L33
	HealthComp = CreateDefaultSubobject<USTUHealthComponent>("HealthComponent");
	//tworzymy komponent zdrwowia, komponent jest czysto logiczny - nie ma sceny ani wizualizacji nie jest widoczny w grze wiec dla tego nie ma potrzeby przypinania go do innego komponentu

	HealthTextComp = CreateDefaultSubobject<UTextRenderComponent>("HealthTextComponent");
	//tworzymy komponent tekstowy, który będzie wyświetlał wartość zdrowia postaci w grze
	HealthTextComp->SetupAttachment(RootComponent);
	//przypinamy komponent tekstowy do głównego komponentu postaci
	//S5 L44
	HealthTextComp->bOwnerNoSee = true;
	//ustawiamy aby komponent tekstowy nie był widoczny dla właściciela postaci czyli dla gracza który steruje tą postacią

}

// Called when the game starts or when spawned
void ASTUBaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	//S4 L33
	check(HealthComp);
	check(HealthTextComp);
	check(GetCharacterMovement());
	//sprawdzamy czy komponenty zdrowia i tekstu zdrowia zostały poprawnie utworzone, jeśli nie to wyświetli błąd w logach i zatrzyma grę
	//makro działa tylko w środowisku deweloperskim i testowym, w wersji produkcyjnej nie działa

	//S4 L37
	OnHealthChanged(HealthComp->GetHealth());
	//wywołujemy funkcję OnHealthChanged z funkcją która zwraca Health z klasy HealthComponent w BeginPlay aby od samego początku gry ustawić prawidłową ilość życia naszej postaci
	HealthComp->OnDeathDelegate.AddUObject(this, &ASTUBaseCharacter::OnDeath);
	//podpinamy funkcję OnDeath do delegata OnDeathDelegate przy użyciu AddUObject - ponieważ delegat jest używany tylko w C++

	HealthComp->OnHealthChangedDelegate.AddUObject(this, &ASTUBaseCharacter::OnHealthChanged);
	//podpinamy funkcje OnHealthChanged do delegata OnHealthChangedprzy użyciu AddUObject - ponieważ delegad jrst używany tylko w C++

	//S4 L40
	LandedDelegate.AddDynamic(this, &ASTUBaseCharacter::OnGroundLanded);
	//łączymy delegad który wywołany jest podczas lądowania(klasa na której zbudowana jest londująca postać, funkcja która ma być wywoływana przy lądowaniu)

	//S5 L43
	GetMesh()->HideBoneByName("weapon_r", EPhysBodyOp::PBO_None);
	//ukrywamy kość po nazwie - w tej kości jest domyślna broń postaci (nazwa kości, enum to struktura danych PBO_None oznacza 0 czyli nic nie rób)
	SpawnWeapon();
}

// Called every frame
void ASTUBaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//S4 L33
	//const float Health = HealthComp->GetHealth();
	//nowa zmienna pobiera wartość zdrowia z STUHealthComponent za pomocą funkcji GetHealth
	//HealthTextComp->SetText(FText::FromString(FString::Printf(TEXT("Health: %.0f"), Health)));
	//TextRandomComponent posiada funkcję SetText aby ustawić tekst(pobiera FText ale ma w sobie funkcję FromString aby przekonwertować na string(FString ma funkcję Printf aby sformatować tekst i
	//wstawić wartość zmiennej Health do tekstu a %.0f oznacza że chcemy aby wyświetlić zmienną float jako liczbę całkowitą bez miejsc po przecinku
	//float konwertujemy na string a następnie na FText aby zadziałała funkcja SetText, która ustawia tekst w grze na ekranie

	//S4 L34
	//TakeDamage(0.2f, FDamageEvent{}, Controller, this);
	//zadaj obrażenia (ilość obrażeń jakie zamieżamy zadać, zdażenie powodujące obrażenia każde zdażenie wywołuje odpowiedniego delegata - może być DamageEvent czyli takie ogólne PointDamageEvent
	//czyli punktowe jak pocisk czy broń tnąca lub RadialDamageEvent czyli obrażenia obszarowe jak granat wybuch itp my mamy po prostu zwykłe DamageEvent czyli nasz delegat to OnTakeAnyDamage,
	//wskaźnik na kontroler który zadaje obrażenia - tutaj możemy określić czy np kontroler jest w naszej drużyni czy w przeciwnej, wskaźnik na aktora który zadaje obrażenia granat kula nóż itp
	//tutaj szkodzimy sobie)

}
//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
//funkcja inicjująca powiązania akcji wyjściowych
void ASTUBaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	//konfiguracja powiązań akcji wyjściowych, czyli powiązanie akcji z funkcjami, które mają być wywołane przy danej akcji
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASTUBaseCharacter::Move);
		// Looking
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ASTUBaseCharacter::Look);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ASTUBaseCharacter::Look);

		//S3 L29 Run
		EnhancedInputComponent->BindAction(RunAction, ETriggerEvent::Triggered, this, &ASTUBaseCharacter::StartRunning);
		EnhancedInputComponent->BindAction(RunAction, ETriggerEvent::Completed, this, &ASTUBaseCharacter::StopRunning);
	}
	else
	{
		UE_LOG(LogSTUBaseCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}
//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
void ASTUBaseCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}
//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
void ASTUBaseCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}
//S3 L29 funkcja odpowiedzialna za bieganie postaci
void ASTUBaseCharacter::StartRunning()
{
	WantsToRun = true;
	//UE_LOG(LogBaseCharacter, Warning, TEXT("Running"));
}
//S3 L29 funkcja odpowiedzialna za bieganie postaci
void ASTUBaseCharacter::StopRunning()
{
	
	WantsToRun = false;
	//UE_LOG(LogBaseCharacter, Warning, TEXT("Not Running"));
}

//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
void ASTUBaseCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		//szukamy w którą strone idziemy
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		//dostajemy wektor do przodu
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		//dostajemy wektr w prawo 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);

		//S3 L29 sprawdzamy czy poruszamy się do przodu czy nie po przez zmienną Forward, która jest dodatnia gdy poruszamy się do przodu i ujemna gdy poruszamy się do tyłu i 0 gdy stoimi
		if (Forward > 0)
		{
			IsMovingForward = true;
			//UE_LOG(LogBaseCharacter, Warning, TEXT("Moving Forward"));
		}
		else
		{
			IsMovingForward = false;
			//UE_LOG(LogBaseCharacter, Warning, TEXT("Not Moving Forward"));
		}
	}
}
//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
void ASTUBaseCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		//dodajemy yaw and pitch wejsciowe do kontrolera
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}
//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
void ASTUBaseCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();

}
//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
void ASTUBaseCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

//S3 L29
bool ASTUBaseCharacter::IsRunning() const
{
	return WantsToRun && IsMovingForward && !GetVelocity().IsZero();
	//funcka zwraca prawde jeśli WantsToRun jest prawdą czyli jeśli mamy wciśnięty shift i IsMovingForward jest prawdą czyli jeśli postać porusza się do przodu oraz
	//!GetVelocity().IsZero() czyli jeśli postać się porusza jej prędkość nie jest zerowa np. gdy utknie na przeszkodze
}

float ASTUBaseCharacter::GetMovementDirection() const
{
	//S3 L30
	if (GetVelocity().IsZero()) return 0.0; //jesli prędkość postaci jest zerowa to zwracamy 0.0 bo nie ma kierunku ruchu
	const FVector VelocityNormal = GetVelocity().GetSafeNormal(); //pobieramy wektor prędkości postaci i normalizujemy go
	const float AngleBetween = FMath::Acos(FVector::DotProduct(GetActorForwardVector(), VelocityNormal)); //obliczamy kąt między wektorem kierunku postaci a wektorem prędkości
	const FVector CrossProduct = FVector::CrossProduct(GetActorForwardVector(), VelocityNormal); //obliczamy iloczyn wektorowy między wektorem kierunku postaci a wektorem prędkości
	const float Degrees = FMath::RadiansToDegrees(AngleBetween); //konwertujemy kąt z radianów na stopnie
	return CrossProduct.IsZero() ? Degrees : Degrees * FMath::Sign(CrossProduct.Z);
	//sprawdzamy czy iloczyn wektorowy jest zerowy jeśli tak to zwracamy kąt w stopniach jeśli nie to zwracamy kąt w stopniach mnożony przez znak z iloczynu wektorowego z osi Z
}

void ASTUBaseCharacter::OnDeath()
{
	//S4 L37
	UE_LOG(LogBaseCharacter, Warning, TEXT("Player %s is dead"), *GetName());

	PlayAnimMontage(DeathAnimMontage);
	//odtwarzamy animację śmierci (wskażnik do animacji)
	
	GetCharacterMovement()->DisableMovement();
	//wyłączanie ruchu postaci

	SetLifeSpan(5.0f);
	//ustawiamy czas do zniknięcia ciała postaci na 5s

	//S4 L38
	if (Controller) //sprawdzamy czy postać zawiera wskaźnik do kontrolera
	{
		Controller->ChangeState(NAME_Spectating);
		//z kontrolera wywołujemy funkcję zmiany stanu gdzie możemy zmienić klasę kontrolera (przypisujemy klase kontrolera którą mamy ustawioną w GameMode);
	}
}

void ASTUBaseCharacter::OnHealthChanged(float ChangedHealth)
{
	//S4 L37
	HealthTextComp->SetText(FText::FromString(FString::Printf(TEXT("%0.f"), ChangedHealth)));
	//TextRandomComponent posiada funkcję SetText aby ustawić tekst(pobiera FText ale ma w sobie funkcję FromString aby przekonwertować na string(FString ma funkcję Printf aby sformatować tekst i
	//wstawić wartość zmiennej ChangedHealth do tekstu a %.0f oznacza że chcemy aby wyświetlić zmienną float jako liczbę całkowitą bez miejsc po przecinku
	//float konwertujemy na string a następnie na FText aby zadziałała funkcja SetText, która ustawia tekst w grze na ekranie
}

void ASTUBaseCharacter::OnGroundLanded(const FHitResult& Hit)
{
	//S4 L40
	const float FallVelocityZ = -GetCharacterMovement()->Velocity.Z;
	//pobieramy prędkość postaci z osi Z ale tylko przy lądowaniu

	UE_LOG(LogBaseCharacter, Warning, TEXT("On landed: %f"), FallVelocityZ);

	if (FallVelocityZ < LandedDamageVelocity.X) return;

	const float FinaleDamage = FMath::GetMappedRangeValueClamped(LandedDamageVelocity, LandedDamage, FallVelocityZ);
	//otrzymamy liczbę z zakresu wyjściowego czyli u nas LandedDamage dzięki porównaniu wartości do zakresu wejściowego i to będzie nasz % otrzymanych obrażeń przy upadku(zakres wejściowy, zakres wyjściowy, wartoć którą ma 
	//porównywać do zakresu wejściowego - my prędkość z jaką spadliśmy)
	UE_LOG(LogBaseCharacter, Warning, TEXT("Finale damage: %f"), FinaleDamage);

	TakeDamage(FinaleDamage, FDamageEvent{}, Controller, this);
	//zadaj obrażenia (ilość obrażeń jakie zamieżamy zadać, zdażenie powodujące obrażenia każde zdażenie wywołuje odpowiedniego delegata - może być DamageEvent czyli takie ogólne PointDamageEvent
	//czyli punktowe jak pocisk czy broń tnąca lub RadialDamageEvent czyli obrażenia obszarowe jak granat wybuch itp my mamy po prostu zwykłe DamageEvent czyli nasz delegat to OnTakeAnyDamage,
	//wskaźnik na kontroler który zadaje obrażenia - tutaj możemy określić czy np kontroler jest w naszej drużyni czy w przeciwnej, wskaźnik na aktora który zadaje obrażenia granat kula nóż itp 
	//tutaj szkodzimy sobie)

}

void ASTUBaseCharacter::SpawnWeapon() //funkcja odradzi broń i przyczepi ją do naszego gniazda WeaponSocket
{
	//S5 L43
	if (!GetWorld()) return;
	//jeśli wskaźnik do świata gry jest zerowy natychmiast wyjdz z funkcji

	const auto SpawnWeapon = GetWorld()->SpawnActor<ASTUBaseWeapon>(WeaponClass);
	//odrodzenie aktora - funkcja zwraca wskaźnik do odrodzonego aktora<typ klasy tego aktora który chcemy odrodzić>(zmienna szablonowa gdzie mamy naszego aktora tu broń BP_RifleWeapon);
	
	if (SpawnWeapon)
	{
		FAttachmentTransformRules AttachmentRule(EAttachmentRule::SnapToTarget, false);
		//struktura z regułami przekształcenia załaczników (wartość transformacji - dziedziczy transformację komponentu, parametr odpowiada za symulację ciał fizycznych)
		SpawnWeapon->AttachToComponent(GetMesh(), AttachmentRule, "WeaponSocket");
		//dołączamy komponent(wskaźnik do komponentu do którego chcemy dołączyć aktora, transformacja w jakiej ma odrodzić się aktor, opcjonalnie nazwa gniazda w którym się ma odrodzić);
	}
}
