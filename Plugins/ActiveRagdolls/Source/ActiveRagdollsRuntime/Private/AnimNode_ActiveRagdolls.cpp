#include "AnimNode_ActiveRagdolls.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(AnimNode_ActiveRagdolls)

void FAnimNode_ActiveRagdolls::Initialize_AnyThread(const FAnimationInitializeContext& Context)
{
	FAnimNode_Base::Initialize_AnyThread(Context);
	StartPose.Initialize(Context);
}

void FAnimNode_ActiveRagdolls::CacheBones_AnyThread(const FAnimationCacheBonesContext& Context)
{
	StartPose.CacheBones(Context);
}

void FAnimNode_ActiveRagdolls::Update_AnyThread(const FAnimationUpdateContext& Context)
{
	StartPose.Update(Context);
}

void FAnimNode_ActiveRagdolls::Evaluate_AnyThread(FPoseContext& Output)
{
	// Evaluate directly into the caller's context to preserve curves and custom attributes alongside the pose.
	StartPose.Evaluate(Output);
}

void FAnimNode_ActiveRagdolls::GatherDebugData(FNodeDebugData& DebugData)
{
	DebugData.AddDebugItem(DebugData.GetNodeName(this));
	StartPose.GatherDebugData(DebugData);
}
