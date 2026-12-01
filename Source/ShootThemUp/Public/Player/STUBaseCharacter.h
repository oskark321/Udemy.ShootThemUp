// Shoot Them Up Game, All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "STUBaseCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
struct FInputActionValue;
class USTUHealthComponent;
class UTextRenderComponent;
class ASTUBaseWeapon;

DECLARE_LOG_CATEGORY_CLASS(LogSTUBaseCharacter, All, All);

UCLASS()
class SHOOTTHEMUP_API ASTUBaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASTUBaseCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
	//funkcja inicjująca powiązania akcji wyjściowych
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//akcja skoku
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* JumpAction;

	//akcja ruchu przod/tyl
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	//rozgladania sie ale pad
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	//akcja rozgladania sie myszka
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MouseLookAction;

	//S3 L29 akcja biegabia
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* RunAction;

	//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
	//funkcja wywołana przy ruchu
	void Move(const FInputActionValue& Value);

	//funkcja wywolana przy rozglądaniu się
	void Look(const FInputActionValue& Value);

	//S3 L29 funkcje odpowiedzialne za bieganie postaci
	void StartRunning();
	void StopRunning();

	//S4 L40
	UPROPERTY(EditAnywhere, Category = "Movement")
	FVector2D LandedDamageVelocity = FVector2D(900.0f, 1200.0f);
	//zmienna odpowiadająca za ograniczenie prędkości przy którym zostaną wyrządzone szkody (od 900 będą nam zadawane szkody, powyżej prędkości 1200 czeka śmierć naszej postaci) pomiędzy 900 a 1200 obrażenia będą zadawane proporcjonalnie

	UPROPERTY(EditAnywhere, Category = "Movement")
	FVector2D LandedDamage = FVector2D(10.0f, 100.0f);
	//ta zmienna będzie odpowiedzialna za ograniczenia damage jakie zada nam odpowiednia prędkość
	
	//S5 L43
	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<ASTUBaseWeapon> WeaponClass;
	//zmienna szablonowa gdzie możemy dodać BP tylko <wyznaczonej tutaj klasy> no i nazwa

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//S3 L25 L26 a raczej z połączeniem z poprzednim kursem
	//funkcja obsługująca ruch z dowolnego źródła wejściowego
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoMove(float Right, float Forward);

	//funkcja obsługująca rozglądanie się z dowolnego źródła wejściowego
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoLook(float Yaw, float Pitch);

	//funkcja obsługująca rozpoczęcie skoku z dowolnego źródła wejściowego
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpStart();

	//funckja obsługująca zakończenie skoku z dowolnego źródła wejściowego
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpEnd();

	//S3 L29
	//UFUNCTION(BlueprintCallable aby funkcja była widoczna w BP) const aby funkcja nie modyfikowała żadnych danych wewnętrznych klasy
	UFUNCTION(BlueprintCallable, Category = "Movement")
	bool IsRunning() const;

	//S3 L30
	//UFUNCTION(BlueprintCallable aby funkcja była widoczna w BP) const aby funkcja nie modyfikowała żadnych danych wewnętrznych klasys
	UFUNCTION(BlueprintCallable, Category = "Movement")
	float GetMovementDirection() const; //zwraca kierunek ruchu postaci

private:
	//S3 L24
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USpringArmComponent* SpringArmComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UCameraComponent* CameraComp;

	//S4 L33
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USTUHealthComponent* HealthComp;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UTextRenderComponent* HealthTextComp; //komponent renderowania tekstu

	//S4 L37
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* DeathAnimMontage;
	//zmienna gdzie w edytorze użyjemy pliku AnimMontage z animacją śmierci
	
	//S3 L29
	bool WantsToRun = false;
	bool IsMovingForward = false;

	//S4 L37
	void OnDeath();
	void OnHealthChanged(float ChangedHealth); //funkcaj do delegata aby w niej aktualizoawć wyświetlane życie a nie w każdej klatce

	//S4 L40
	UFUNCTION()
	void OnGroundLanded(const FHitResult& Hit);

	//S5 L43
	void SpawnWeapon(); //funkcja odradzi broń i przyczepi ją do naszego gniazda WeaponSocket

};
