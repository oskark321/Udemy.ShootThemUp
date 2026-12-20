// Shoot Them Up Game, All Rights Reserved.


#include "Weapon/STUBaseWeapon.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/Controller.h"
#include "Components/SkeletalMeshComponent.h"

DEFINE_LOG_CATEGORY_STATIC(LogBaseWeapon, All, All);
//tworzymy własną kategorię logów które używamy zamiast LogTemp

// Sets default values
ASTUBaseWeapon::ASTUBaseWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	//S5 L43
	WeaponMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>("WeaponMesh");
	SetRootComponent(WeaponMeshComp);

}

// Called when the game starts or when spawned
void ASTUBaseWeapon::BeginPlay()
{
	Super::BeginPlay();

	//S5 L47
	check(WeaponMeshComp);
	//sprawdzamy czy komponent został poprawnie zainicjowany, jeśli nie to pokaże błąd i zatrzyma grę
	
}

void ASTUBaseWeapon::MakeShot()
{
	//S5 L47
	if (!GetWorld()) return;

	FVector TraceStart, TraceEnd;
	if (!GetTraceDate(TraceStart, TraceEnd)) return;

	FHitResult HitResult;
	MakeHit(HitResult, TraceStart, TraceEnd);

	if (HitResult.bBlockingHit) //jeśli w coś trafiliśmy zwara prawdę
	{
		DrawDebugLine(GetWorld(), GetMuzzleWorldLocation(), HitResult.ImpactPoint, FColor::Green, false, 3.0f, 0, 1.0f);
		//narysuj linię tutaj linię jak leci pocisk(pobieramy świat w którym dzałamy, lokalizacja lini początkowej, lokalizacja lini końcowej, kolor linii, czy linia ma zostać tutaj znika,
		//czas po jakim znika linia, kolejność w jakiej rysowana jest głębokość, grubość linii)
		DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 10.0f, 32, FColor::Red, false, 10.0f);
		//narysuj kulę w miejscu trafienia pocisku (pobieramy świat w którym dzałamy, lokalizacja miejsca trafienia, promień kuli, ilość segmentów kuli, kolor kuli, czy kula ma zostać czy zniknąć tutaj znika,
		//czas po jakim zniknie kula jeśli znika)

		//UE_LOG(LogBaseWeapon, Warning, TEXT("Bone: %s"), *HitResult.BoneName.ToString());
	}
	else
	{
		DrawDebugLine(GetWorld(), GetMuzzleWorldLocation(), TraceEnd, FColor::Blue, false, 3.0f, 0, 1.0f);
	}

}
void ASTUBaseWeapon::StartFire()
{
	//S5 L45
	//UE_LOG(LogBaseWeapon, Warning, TEXT("Fire"));

	//S5 L47
	MakeShot();
}

APlayerController* ASTUBaseWeapon::GetPlayerController() const //funkcja zwraca kontroler gracza
{
	//S5 L47
	const auto Player = Cast<ACharacter>(GetOwner());
	//pobieramy właściciela broni i rzutujemy go na klasę ACharacter
	if (!Player) return nullptr;
	return Player->GetController<APlayerController>();
	//pobieramy kontroler właściciela broni i rzutujemy go na klasę APlayerController czyli kontroler gracza
	
}

bool ASTUBaseWeapon::GetPlayerViewPoint(FVector& ViewLocation, FRotator& ViewRotation) const //funkcja zwraca punkt widzenia gracza (zmienne referencyjne, istniejące w MakeShot())
{
	const auto Controller = GetPlayerController();
	if (!Controller) return false;

	Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
	//pobieramy punkt widzena gracza z lokalizcji i rotacji kamery - sa przekazywane do funkcji przez odniesienie &
	return true;
}

FVector ASTUBaseWeapon::GetMuzzleWorldLocation() const //funkcja pobierająca lokalizację gniazda do wystrzału
{
	return WeaponMeshComp->GetSocketLocation(MuzzleSocketName);
	//zwracamy lokalizację gniazda 
}

bool ASTUBaseWeapon::GetTraceDate(FVector& TraceStart, FVector& TraceEnd) const
//funkcja pobierająca początkowy i końcowy wektor(zmienne referencyjne przekazywane, istnieją w funnkcji MakeShot() i tam są przekazywane)
{
	FVector ViewLocation;
	FRotator ViewRotation;
	if (!GetPlayerViewPoint(ViewLocation, ViewRotation)) return false;

	//const FTransform SocketTransform = WeaponMeshComp->GetSocketTransform(MuzzleSocketName); - zastą[pione za funkcje GetMuzzleWorldLocation()
	//poobieramy transformację całego gniazda z którego będzie wystrzeliwany pocisk
	TraceStart = ViewLocation;						//SocketTransform.GetLocation();
	//pobieramy lokalizację gniazda z którego bedzie wystrzeliwany pocisk
	const FVector ShootDirection = ViewRotation.Vector();			//SocketTransform.GetRotation().GetForwardVector();
	//pobieramy kierubek w którym będzie wystrzeliwany pocisk
	TraceEnd = TraceStart + ShootDirection * ShootingRange;
	//wyliczamy koniec lini stzału na podstawie kierunku i zasięgu strzału dodanego do lokalizacji gniazda z którego będzie wystrzeliwany pocisk

	return true;
}

void ASTUBaseWeapon::MakeHit(FHitResult& HitResult, const FVector& TraceStart, const FVector& TraceEnd)
//funkcja wykonująca śledzeei lini(zmienne referencyjne przekazywane, istnieją w funnkcji MakeShot() i tam są przekazywane)
{
	if (!GetWorld()) return;

	FCollisionQueryParams CollisionQueryParams;
	//parametr zapytania o kolizję
	CollisionQueryParams.AddIgnoredActor(GetOwner());
	//dodadejmy do parametrów kolizji aktora którego ma ignorować tutaj gracza
	GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECollisionChannel::ECC_Visibility, CollisionQueryParams);
	//śledzenie lini pojedynczego kanału(struktura typu FHitResult gdzie zapisane są informacje o trafieniu, początek lini, koniec lini, jaki kanał kolizji ma być śledzony tutaj wzystkie widoczne
	//obiekty, parametry kolizji)
}



