// Shoot Them Up Game, All Rights Reserved.


#include "Components/STUWeaponComponent.h"
#include "Weapon/STUBaseWeapon.h"
#include "GameFramework/Character.h"


// Sets default values for this component's properties
USTUWeaponComponent::USTUWeaponComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

}


// Called when the game starts
void USTUWeaponComponent::BeginPlay()
{
	Super::BeginPlay();

	//S5 L45
	SpawnWeapon();
}

void USTUWeaponComponent::SpawnWeapon() //funkcja odradzi broń i przyczepi ją do naszego gniazda WeaponSocket
{
	//S5 L43 i 45
	if (!GetWorld()) return;
	//jeśli wskaźnik do świata gry jest zerowy natychmiast wyjdz z funkcji

	ACharacter* Character = Cast<ACharacter>(GetOwner());
	//pobieramy właściciela postaci i rzutujemy go na typ ACharacter, jeśli właściciel nie jest postacią to wskaźnik Character będzie zerowy
	if (!Character) return;

	CurrentWeapon = GetWorld()->SpawnActor<ASTUBaseWeapon>(WeaponClass);
	//odrodzenie aktora - funkcja zwraca wskaźnik do odrodzonego aktora<typ klasy tego aktora który chcemy odrodzić>(zmienna szablonowa gdzie mamy naszego aktora tu broń RifleWeapon);

	if (!CurrentWeapon) return;
	
	FAttachmentTransformRules AttachmentRule(EAttachmentRule::SnapToTarget, false);
	//struktura z regułami przekształcenia załaczników (wartość transformacji - dziedziczy transformację komponentu, parametr odpowiada za symulację ciał fizycznych)
	CurrentWeapon->AttachToComponent(Character->GetMesh(), AttachmentRule, WeaponAttachmentSocketName);
	//dołączamy komponent(wskaźnik do komponentu do którego chcemy dołączyć aktora, transformacja w jakiej ma odrodzić się aktor, opcjonalnie nazwa gniazda w któym się ma odrodzić);

	//S5 L47
	CurrentWeapon->SetOwner(Character);
	//ustawiamy właściciela broni na naszą postać czyli postać która posiada komponent broni, aby w funkcji MakeShot() w kalsie BaseWeapon można było pobrać właściciela broni i 
	//rzutować go na klasę ACharacter
	
}

void USTUWeaponComponent::Fire()
{
	//S5 L45
	if (!CurrentWeapon) return;
	CurrentWeapon->StartFire();
	//jeśli wskaźnik do aktualnej broni nie jest zerowy wywołujemy funkcję StartFire() z klasy ASTUBaseWeapon dla tego CurrentWeapon czyli nasza aktualna broń ponieważ będziemy mieli kilka broni
}
