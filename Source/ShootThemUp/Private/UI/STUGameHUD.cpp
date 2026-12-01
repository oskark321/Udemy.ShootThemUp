// Shoot Them Up Game, All Rights Reserved.


#include "UI/STUGameHUD.h"
#include "Engine/Canvas.h"

void ASTUGameHUD::DrawHUD()
{
	//S5 L44
	Super::DrawHUD();
	DrawCrossHair();
}

void ASTUGameHUD::DrawCrossHair()
{
	//S5 L44
	//int32 SizeX = Canvas->SizeX;
	//int32 SizeY = Canvas->SizeY;
	//przy pomocy Canvas pobieramy rozmiar ekranu
	const TInterval<float> Center(Canvas->SizeX * 0.5f, Canvas->SizeY * 0.5f);
	//tworzymy zmienna Center typu TInterval - jest to klasa szablonowa, która przechowuje dwie wartości <typu float> (MIN i MAX w tym przypadku środek ekranu)
	const float HalfLineSize = 10.0f;
	//zmienna przechowywująca połowę lini celownika
	const float LineThickness = 2.0f;
	//zmienna odpowiedzialna za grubość linii celownika
	FLinearColor LineColor = FLinearColor::Green;
	//zmienna odpowiedzialna za kolor linii celownika
	DrawLine(Center.Min - HalfLineSize, Center.Max, Center.Min + HalfLineSize, Center.Max, LineColor, LineThickness);
	//rysujemy poziomą linie celownika (współrzędne linii początekX, początekY, koniecX, koniecY, kolor linii, grubość linii)
	DrawLine(Center.Min, Center.Max - HalfLineSize, Center.Min, Center.Max + HalfLineSize, LineColor, LineThickness);
	//rysujemy poziomą linie celownika

}
