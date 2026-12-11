// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "DevWatermarkSettings.generated.h"

UENUM()
enum class EDevWatermarkBuildNameMode
{
	Default,
	AlwaysShowWorkInProgress,
	ShowWorkInProgressOnlyInEditor
};

/**
 * 
 */
UCLASS( Config = DevWatermark, DefaultConfig )
class DEVWATERMARK_API UDevWatermarkSettings : public UObject
{
	GENERATED_BODY()

public:
	UDevWatermarkSettings();

	/** UMG widget class to use for dev notice. */
	UPROPERTY(Config, EditAnywhere, Category = "Watermark")
	TSubclassOf<class UDevWatermarkWidget> WidgetClass;
	
	UPROPERTY(Config, EditAnywhere, Category = "Watermark")
	FSlateFontInfo Font;
	
	UPROPERTY(Config, EditAnywhere, Category = "Watermark")
	FLinearColor Color = FLinearColor(1.f, 1.f, 1.f, 0.2f);

	UPROPERTY(Config, EditAnywhere, Category = "Watermark", meta = (ClampMin=1, ClampMax=20))
	int16 Num = 9;

	UPROPERTY(Config, EditAnywhere, Category = "Watermark", meta = (ClampMin=0.1, ClampMax=60))
	float UpdateTime = 3.f;
	
	UPROPERTY(Config, EditAnywhere, Category = "Watermark", meta = (ClampMin=0, ClampMax=256))
	float ClipX = 16.f;
	
	UPROPERTY(Config, EditAnywhere, Category = "Watermark", meta = (ClampMin=0, ClampMax=256))
	float ClipY = 16.f;

	
	UPROPERTY(Config, EditAnywhere, Category = "Build Name")
	bool bShowBuildName = true;
	
	UPROPERTY(Config, EditAnywhere, Category = "Build Name", meta = (EditCondition=bShowBuildName))
	EDevWatermarkBuildNameMode BuildNameBehavior = EDevWatermarkBuildNameMode::Default;

	UPROPERTY(Config, EditAnywhere, Category = "Build Name", meta = (EditCondition=bShowBuildName))
	FString WorkInProgressText = TEXT("Work in Progress. Subject to change");
};
