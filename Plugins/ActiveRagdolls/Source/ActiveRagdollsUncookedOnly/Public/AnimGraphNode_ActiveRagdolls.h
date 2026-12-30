#pragma once

#include "AnimGraphNode_Base.h"
#include "AnimNode_ActiveRagdolls.h"
#include "AnimGraphNode_ActiveRagdolls.generated.h"

UCLASS()
class ACTIVERAGDOLLSUNCOOKEDONLY_API UAnimGraphNode_ActiveRagdolls : public UAnimGraphNode_Base
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = Settings)
	FAnimNode_ActiveRagdolls Node;

	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FText GetTooltipText() const override;
};
