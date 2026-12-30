#include "AnimGraphNode_ActiveRagdolls.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(AnimGraphNode_ActiveRagdolls)

#define LOCTEXT_NAMESPACE "AnimGraphNode_ActiveRagdolls"

FText UAnimGraphNode_ActiveRagdolls::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	return LOCTEXT("Title", "Active Ragdolls");
}

FText UAnimGraphNode_ActiveRagdolls::GetTooltipText() const
{
	return LOCTEXT("Tooltip", "Passes Start Pose through unchanged, including curves and custom attributes.");
}

#undef LOCTEXT_NAMESPACE
