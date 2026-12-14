#pragma once
#include "../Component.h"
#include "../../Objects/Object.h"
#include <glm/glm.hpp>

class CanvasComponent;

struct UiRect {
	glm::vec2 pos = glm::vec2(0.0f);
	glm::vec2 size = glm::vec2(0.0f);

	glm::vec2 Max() const { return pos + size; }
	glm::vec2 Center() const { return pos + size * 0.5f; }

	bool Contains(glm::vec2 p) const {
		return p.x >= pos.x && p.y >= pos.y && p.x < pos.x + size.x && p.y < pos.y + size.y;
	}

	UiRect Intersect(const UiRect& o) const {
		glm::vec2 mn = glm::max(pos, o.pos);
		glm::vec2 mx = glm::min(Max(), o.Max());
		return UiRect{ mn, glm::max(mx - mn, glm::vec2(0.0f)) };
	}
};

enum class AnchorPreset {
	Custom = 0,
	Center = 1,
	TopLeft = 2,
	TopCenter = 3,
	TopRight = 4,
	BottomLeft = 5,
	BottomCenter = 6,
	BottomRight = 7,
	FullRect = 8,
	CenterLeft = 9,
	CenterRight = 10,
	LeftWide = 11,
	TopWide = 12,
	RightWide = 13,
	BottomWide = 14,
	VCenterWide = 15,
	HCenterWide = 16
};

enum class RectSide { Left = 0, Top = 1, Right = 2, Bottom = 3 };

enum class GrowDirection { Begin = 0, End = 1, Both = 2 };

enum class PresetResizeMode { MinSize, KeepWidth, KeepHeight, KeepSize };

enum SizeFlags {
	SizeShrinkBegin = 0,
	SizeFill = 1,
	SizeExpand = 2,
	SizeShrinkCenter = 4,
	SizeShrinkEnd = 8
};

class RectTransformComponent : public ComponentBase<RectTransformComponent>
{
public:
	RectTransformComponent(Object* parent);
	RectTransformComponent() = default;

	virtual void Activate();
	virtual void OnDelete();
	virtual void ProcessInspectorUI();
	virtual void CopyTo(Object* other);
	virtual void Serialize(BinaryWriter& w);
	virtual void Deserialize(BinaryReader& r);

	AnchorPreset anchorPreset = AnchorPreset::Custom;

	glm::vec2 anchorMin = glm::vec2(0.5f);
	glm::vec2 anchorMax = glm::vec2(0.5f);
	glm::vec2 offsetMin = glm::vec2(-50.0f);
	glm::vec2 offsetMax = glm::vec2(50.0f);
	glm::vec2 minSize = glm::vec2(0.0f);

	GrowDirection growH = GrowDirection::End;
	GrowDirection growV = GrowDirection::End;

	int sizeFlagsH = SizeFill | SizeExpand;
	int sizeFlagsV = SizeFill | SizeExpand;
	float stretchRatio = 1.0f;

	glm::vec2 GetCombinedMinSize() const;
	bool IsInContainer() const;
	void ResolveAs(const UiRect& r) { rect = r; ResolveChildren(); }

	void SetAnchorPreset(AnchorPreset preset);
	void SetAnchorsPreset(AnchorPreset preset, bool keepOffsets = false);
	void SetAnchorsAndOffsetsPreset(AnchorPreset preset, PresetResizeMode mode = PresetResizeMode::MinSize, float margin = 0.0f);
	AnchorPreset DetectAnchorPreset() const;

	float GetAnchor(RectSide side) const;
	float GetOffset(RectSide side) const;
	void SetAnchor(RectSide side, float value, bool keepOffset = false, bool pushOppositeAnchor = true);
	void SetOffset(RectSide side, float value);

	void SetAnchors(glm::vec2 anchorMin, glm::vec2 anchorMax);
	void SetOffsets(glm::vec2 offsetMin, glm::vec2 offsetMax);
	void SetMinSize(glm::vec2 minSize);
	void SetAnchoredRect(glm::vec2 centerFromAnchor, glm::vec2 size);
	void SetGrowDirection(GrowDirection horizontal, GrowDirection vertical);

	glm::vec2 GetPosition() const;
	void SetPosition(glm::vec2 position);
	void SetSize(glm::vec2 size);

	glm::vec2 GetCurrentSize() const;
	bool IsStretched() const { return anchorMin != anchorMax; }
	const UiRect& GetRect() const { return rect; }

	void Resolve(const UiRect& parentRect);
	void ResolveTree(const UiRect& parentRect);

	UiRect GetParentRect() const;
	CanvasComponent* FindCanvas() const;
	void MarkDirty();
private:
	UiRect ComputeRect(const UiRect& parentRect) const;

	void SetLocalRect(glm::vec2 position, glm::vec2 size);
	void ResolveChildren();
	void ProcessContainerChildUI();

	UiRect rect;
};