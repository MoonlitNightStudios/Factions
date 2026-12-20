// Copyright Epic Games, Inc. All rights reserved.

#pragma once

#include "CoreMinimal.h"

/**
 * A single directed relationship between two faction IDs.
 * Attitude values:
 *   0  -> Neutral
 *   >0 -> Friendly
 *   <0 -> Hostile
 */
USTRUCT()
struct FFactionRelation
{
	GENERATED_BODY()

	UPROPERTY()
	int32 From;

	UPROPERTY()
	int32 To;

	UPROPERTY()
	int32 Attitude;
};

/**
 * Cached set of faction relationships.
 */
USTRUCT()
struct FFactionRelations
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FFactionRelation> Relations;
};
