// Shoot Them Up Game, All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "STUBaseWeapon.generated.h"

class USkeletalMeshComponent;

UCLASS()
class SHOOTTHEMUP_API ASTUBaseWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASTUBaseWeapon();

	//S5 L45
	virtual void StartFire();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//S5 L43
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	USkeletalMeshComponent* WeaponMeshComp;
	//komponent gdzie będzie Mesh naszej broni

	//S5 L47
	void MakeShot();
	//funkcja zawierająca całą logikę strzału

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	FName MuzzleSocketName = "MuzzleSocket";
	//nazwa gniazda gdzie będzie wystrzeliwany pocisk

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shooting")
	float ShootingRange = 1500.0f;
	//zasięg strzału

	APlayerController* GetPlayerController() const;
	//funkcja zwraca kontroler gracza

	bool GetPlayerViewPoint(FVector& ViewLocation, FRotator& ViewRotation) const;
	//funkcja zwraca punkt widzenia gracza (zmienne referencyjne przekazywane, istnieją w funnkcji MakeShot() i tam są przekazywane)

	FVector GetMuzzleWorldLocation() const;
	//funkcja pobierająca lokalizację gniazda do wystrzału

	bool GetTraceDate(FVector& TraceStart, FVector& TraceEnd) const;
	//funkcja pobierająca początkowy i końcowy wektor(zmienne referencyjne przekazywane, istnieją w funnkcji MakeShot() i tam są przekazywane)

	void MakeHit(FHitResult& HitResult, const FVector& TraceStart, const FVector& TraceEnd);
	//funkcja wykonująca śledzeei lini(zmienne referencyjne przekazywane, istnieją w funnkcji MakeShot() i tam są przekazywane)
};
