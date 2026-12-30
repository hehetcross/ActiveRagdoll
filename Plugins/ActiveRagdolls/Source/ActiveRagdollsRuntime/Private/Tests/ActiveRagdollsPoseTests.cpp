#if WITH_DEV_AUTOMATION_TESTS

#include "AnimNode_ActiveRagdolls.h"
#include "Animation/AnimInstanceProxy.h"
#include "Animation/AttributesContainer.h"
#include "Animation/BuiltInAttributeTypes.h"
#include "Animation/Skeleton.h"
#include "Misc/AutomationTest.h"
#include "Misc/MemStack.h"
#include "ReferenceSkeleton.h"

namespace UE::ActiveRagdolls::Tests
{
struct FInputPose : FAnimNode_Base
{
	const FName CurveName = TEXT("Stride");
	const Anim::FAttributeId AttributeId{TEXT("Step"), FCompactPoseBoneIndex(1)};
	FTransform Root;
	FTransform Child;
	float CurveValue = 0.0f;
	int32 Step = 0;

	int32 Initializations = 0;
	int32 BoneCaches = 0;
	int32 Updates = 0;
	int32 Evaluations = 0;
	float DeltaTime = 0.0f;

	virtual void Initialize_AnyThread(const FAnimationInitializeContext&) override { ++Initializations; }
	virtual void CacheBones_AnyThread(const FAnimationCacheBonesContext&) override { ++BoneCaches; }

	virtual void Update_AnyThread(const FAnimationUpdateContext& Context) override
	{
		++Updates;
		DeltaTime = Context.GetDeltaTime();
	}

	virtual void Evaluate_AnyThread(FPoseContext& Output) override
	{
		++Evaluations;
		Output.Pose[FCompactPoseBoneIndex(0)] = Root;
		Output.Pose[FCompactPoseBoneIndex(1)] = Child;
		Output.Curve.Set(CurveName, CurveValue);
		Output.CustomAttributes.FindOrAdd<FIntegerAnimationAttribute>(AttributeId)->Value = Step;
	}
};

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPosePassThrough, "ActiveRagdolls.Stage01.PosePassThrough",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FPosePassThrough::RunTest(const FString& Parameters)
{
	FMemMark Mark(FMemStack::Get());
	USkeleton* Skeleton = NewObject<USkeleton>();
	{
		FReferenceSkeletonModifier Modifier(Skeleton);
		Modifier.Add(FMeshBoneInfo(TEXT("root"), TEXT("root"), INDEX_NONE), FTransform::Identity);
		Modifier.Add(FMeshBoneInfo(TEXT("child"), TEXT("child"), 0), FTransform::Identity);
	}
	FAnimInstanceProxy Proxy;
	const FBoneIndexType Bones[] = {0, 1};
	Proxy.GetRequiredBones().InitializeTo(Bones, Anim::FCurveFilterSettings(), *Skeleton);

	FInputPose Input;
	FAnimNode_ActiveRagdolls Node;
	Node.StartPose.SetLinkNode(&Input);
	Node.Initialize_AnyThread(FAnimationInitializeContext(&Proxy));
	TestEqual(TEXT("Initialize calls"), Input.Initializations, 1);

	for (int32 Frame = 1; Frame <= 3; ++Frame)
	{
		const FString Label = FString::Printf(TEXT("Frame %d "), Frame);
		if (Frame == 1 || Frame == 3)
		{
			Node.CacheBones_AnyThread(FAnimationCacheBonesContext(&Proxy));
		}
		TestEqual(Label + TEXT("cache calls"), Input.BoneCaches, Frame == 3 ? 2 : 1);
		const float DeltaTime = Frame / 60.0f;
		Node.Update_AnyThread(FAnimationUpdateContext(&Proxy, DeltaTime));
		TestEqual(Label + TEXT("update calls"), Input.Updates, Frame);
		TestEqual(Label + TEXT("delta time"), Input.DeltaTime, DeltaTime, 0.0f);

		Input.Root = FTransform(FRotator(0, Frame * 15, 0), FVector(Frame, 2, 3));
		Input.Child = FTransform(FRotator(Frame * 5, 0, 0), FVector(1, -Frame, 7), FVector(1, 1, 1 + Frame * 0.1));
		Input.CurveValue = Frame * 0.25f;
		Input.Step = Frame * 7;

		FPoseContext Output(&Proxy);
		Output.ResetToRefPose();
		Node.Evaluate_AnyThread(Output);
		TestEqual(Label + TEXT("evaluation calls"), Input.Evaluations, Frame);
		if (TestEqual(Label + TEXT("bone count"), Output.Pose.GetNumBones(), 2))
		{
			TestEqual(Label + TEXT("root"), Output.Pose[FCompactPoseBoneIndex(0)], Input.Root, 0.0f);
			TestEqual(Label + TEXT("child"), Output.Pose[FCompactPoseBoneIndex(1)], Input.Child, 0.0f);
		}
		TestEqual(Label + TEXT("curve count"), Output.Curve.Num(), 1);
		TestEqual(Label + TEXT("Stride"), Output.Curve.Get(Input.CurveName), Input.CurveValue, 0.0f);
		TestEqual(Label + TEXT("attribute count"), Output.CustomAttributes.Num(), 1);
		const auto* Step = Output.CustomAttributes.Find<FIntegerAnimationAttribute>(Input.AttributeId);
		if (TestNotNull(Label + TEXT("child Step"), Step))
		{
			TestEqual(Label + TEXT("Step"), Step->Value, Input.Step);
		}
	}
	TestEqual(TEXT("Total initialize calls"), Input.Initializations, 1);
	TestEqual(TEXT("Total cache calls"), Input.BoneCaches, 2);
	TestEqual(TEXT("Total update calls"), Input.Updates, 3);
	return !HasAnyErrors();
}
}

#endif
