
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "FireInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UFireInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class FPS_GAME_API IFireInterface
{
	GENERATED_BODY()

public:
	virtual void StartWeaponFire() = 0;
};
