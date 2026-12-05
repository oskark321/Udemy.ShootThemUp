// Shoot Them Up Game, All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "STUGameHUD.generated.h"

/**
 * 
 */
UCLASS()
class SHOOTTHEMUP_API ASTUGameHUD : public AHUD
{
	GENERATED_BODY()
	
public:
	//S5 L44
	virtual void DrawHUD() override;
	//funkcja rysująca HUD na ekranie, nadpisujemy funkcję z klasy AHUD w GameMode

private:
	//S5 L44
	void DrawCrossHair();
	//funkcja rysująca krzyżyk na ekranie - nasz celownik
};
