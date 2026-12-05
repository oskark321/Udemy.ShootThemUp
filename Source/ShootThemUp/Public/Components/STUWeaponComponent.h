// Shoot Them Up Game, All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "STUWeaponComponent.generated.h"

class ASTUBaseWeapon;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SHOOTTHEMUP_API USTUWeaponComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USTUWeaponComponent();

	//S5 L45
	void Fire();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//S5 L43 i 45
	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<ASTUBaseWeapon> WeaponClass;
	//zmienna szablonowa gdzie możemy dodać BP tylko <wyznaczonej tutaj klasy> no i nazwa

	UPROPERTY(EditAnywhere, Category = "Weapon")
	FName WeaponAttachmentSocketName = "WeaponSocket";
	//zmienna gdzie mamy nazwę gniazda możemy zmieniać w edytorze


private:
	//S5 L43 i 45
	void SpawnWeapon(); //funkcja odradzi broń i przyczepi ją do naszego gniazda WeaponSocket

	UPROPERTY()
	ASTUBaseWeapon* CurrentWeapon = nullptr;
	//wskaźnik do aktualnie używanej broni, wskaźnik jest prywatny i nie można go ustawić w edytorze ani w BP, więc ustawiamy go w kodzie w funkcji SpawnWeapon
};
