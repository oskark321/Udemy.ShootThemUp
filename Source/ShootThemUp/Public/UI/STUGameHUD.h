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

private:
	//S5 L44
	void DrawCrossHair();
	//funkcja rysująca krzyżyk na ekranie
};
