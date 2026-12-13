#include "../../../Header Files/Components/GUI/RectTransformComponent.h"
#include "../../../Header Files/Components/GUI/CanvasComponent.h"
#include "../../../Header Files/Core/Editor/EditorField.h"
#include "../../../Header Files/Components/GUI/BoxContainerComponent.h"
#include <imgui/imgui.h>
#include <algorithm>
#include <cstdio>

namespace {

	float& AnchorRef(RectTransformComponent& c, RectSide s) {
		switch (s) {
		case RectSide::Left:   return c.anchorMin.x;
		case RectSide::Top:    return c.anchorMin.y;
		case RectSide::Right:  return c.anchorMax.x;
		default:               return c.anchorMax.y;
		}
	}

	float& OffsetRef(RectTransformComponent& c, RectSide s) {
		switch (s) {
		case RectSide::Left:   return c.offsetMin.x;
		case RectSide::Top:    return c.offsetMin.y;
		case RectSide::Right:  return c.offsetMax.x;
		default:               return c.offsetMax.y;
		}
	}

	RectSide Opposite(RectSide s) { return (RectSide)(((int)s + 2) % 4); }
	bool IsHorizontal(RectSide s) { return s == RectSide::Left || s == RectSide::Right; }
	bool IsMinSide(RectSide s) { return s == RectSide::Left || s == RectSide::Top; }

	bool GetPresetAnchors(AnchorPreset p, glm::vec2& mn, glm::vec2& mx) {
		switch (p) {
		case AnchorPreset::TopLeft:      mn = mx = glm::vec2(0.0f, 0.0f); return true;
		case AnchorPreset::TopCenter:    mn = mx = glm::vec2(0.5f, 0.0f); return true;
		case AnchorPreset::TopRight:     mn = mx = glm::vec2(1.0f, 0.0f); return true;
		case AnchorPreset::CenterLeft:   mn = mx = glm::vec2(0.0f, 0.5f); return true;
		case AnchorPreset::Center:       mn = mx = glm::vec2(0.5f, 0.5f); return true;
		case AnchorPreset::CenterRight:  mn = mx = glm::vec2(1.0f, 0.5f); return true;
		case AnchorPreset::BottomLeft:   mn = mx = glm::vec2(0.0f, 1.0f); return true;
		case AnchorPreset::BottomCenter: mn = mx = glm::vec2(0.5f, 1.0f); return true;
		case AnchorPreset::BottomRight:  mn = mx = glm::vec2(1.0f, 1.0f); return true;

		case AnchorPreset::LeftWide:     mn = glm::vec2(0.0f, 0.0f); mx = glm::vec2(0.0f, 1.0f); return true;
		case AnchorPreset::TopWide:      mn = glm::vec2(0.0f, 0.0f); mx = glm::vec2(1.0f, 0.0f); return true;
		case AnchorPreset::RightWide:    mn = glm::vec2(1.0f, 0.0f); mx = glm::vec2(1.0f, 1.0f); return true;
		case AnchorPreset::BottomWide:   mn = glm::vec2(0.0f, 1.0f); mx = glm::vec2(1.0f, 1.0f); return true;
		case AnchorPreset::VCenterWide:  mn = glm::vec2(0.5f, 0.0f); mx = glm::vec2(0.5f, 1.0f); return true;
		case AnchorPreset::HCenterWide:  mn = glm::vec2(0.0f, 0.5f); mx = glm::vec2(1.0f, 0.5f); return true;
		case AnchorPreset::FullRect:     mn = glm::vec2(0.0f, 0.0f); mx = glm::vec2(1.0f, 1.0f); return true;
		default: return false;
		}
	}

	void ComputeAxisOffsets(float aMin, float aMax, float size, float margin, float& offMin, float& offMax) {
		if (aMin != aMax) {
			offMin = margin;
			offMax = -margin;
		}
		else if (aMin <= 0.0f) {
			offMin = margin;
			offMax = margin + size;
		}
		else if (aMin >= 1.0f) {
			offMax = -margin;
			offMin = offMax - size;
		}
		else {
			offMin = -size * 0.5f;
			offMax = size * 0.5f;
		}
	}

}

RectTransformComponent::RectTransformComponent(Object* parent) : ComponentBase<RectTransformComponent>(parent) {
	Name = "Rect Transform Component";
	CanDisable = false;
}

void RectTransformComponent::Activate() {
	Component::Activate();
	MarkDirty();
}

void RectTransformComponent::OnDelete() {
}

CanvasComponent* RectTransformComponent::FindCanvas() const {
	if (!parent) return nullptr;
	for (Object* o = parent->parent; o; o = o->parent) {
		if (CanvasComponent* c = o->GetComponent<CanvasComponent>()) return c;
	}
	return nullptr;
}

UiRect RectTransformComponent::GetParentRect() const {
	if (!parent || !parent->parent) return UiRect{};
	Object* p = parent->parent;

	if (CanvasComponent* canvas = p->GetComponent<CanvasComponent>())
		return UiRect{ glm::vec2(0.0f), canvas->GetCanvasSize() };
	if (RectTransformComponent* prt = p->GetComponent<RectTransformComponent>())
		return prt->rect;
	return UiRect{};
}

void RectTransformComponent::MarkDirty() {
	if (CanvasComponent* canvas = FindCanvas()) canvas->MarkLayoutDirty();
}

UiRect RectTransformComponent::ComputeRect(const UiRect& parentRect) const {
	const glm::vec2 mn = parentRect.pos + anchorMin * parentRect.size + offsetMin;
	const glm::vec2 mx = parentRect.pos + anchorMax * parentRect.size + offsetMax;

	UiRect r;
	r.pos = mn;
	r.size = mx - mn;

	const glm::vec2 combined = GetCombinedMinSize();
	for (int i = 0; i < 2; ++i) {
		if (combined[i] > r.size[i]) {
			const float deficit = r.size[i] - combined[i];
			const GrowDirection g = (i == 0) ? growH : growV;
			if (g == GrowDirection::Begin)
				r.pos[i] += deficit;
			else if (g == GrowDirection::Both)
				r.pos[i] += 0.5f * deficit;
			r.size[i] = combined[i];
		}
	}
	return r;
}

void RectTransformComponent::Resolve(const UiRect& parentRect) {
	if (CanvasComponent* canvas = parent->GetComponent<CanvasComponent>()) {
		rect = UiRect{ glm::vec2(0.0f), canvas->GetCanvasSize() };
		return;
	}
	rect = ComputeRect(parentRect);
}

AnchorPreset RectTransformComponent::DetectAnchorPreset() const {
	for (int i = (int)AnchorPreset::Center; i <= (int)AnchorPreset::HCenterWide; ++i) {
		glm::vec2 mn, mx;
		if (GetPresetAnchors((AnchorPreset)i, mn, mx) && mn == anchorMin && mx == anchorMax)
			return (AnchorPreset)i;
	}
	return AnchorPreset::Custom;
}

void RectTransformComponent::SetAnchorsPreset(AnchorPreset preset, bool keepOffsets) {
	glm::vec2 mn, mx;
	if (!GetPresetAnchors(preset, mn, mx)) return;

	const glm::vec2 parentSize = GetParentRect().size;
	const glm::vec2 oldMinPos = anchorMin * parentSize + offsetMin;
	const glm::vec2 oldMaxPos = anchorMax * parentSize + offsetMax;

	anchorPreset = preset;
	anchorMin = mn;
	anchorMax = mx;

	if (!keepOffsets) {
		offsetMin = oldMinPos - anchorMin * parentSize;
		offsetMax = oldMaxPos - anchorMax * parentSize;
	}
	MarkDirty();
}

void RectTransformComponent::SetAnchorsAndOffsetsPreset(AnchorPreset preset, PresetResizeMode mode, float margin) {
	glm::vec2 mn, mx;
	if (!GetPresetAnchors(preset, mn, mx)) return;

	glm::vec2 newSize = GetCurrentSize();
	switch (mode) {
	case PresetResizeMode::MinSize:    newSize = minSize; break;
	case PresetResizeMode::KeepWidth:  newSize.y = minSize.y; break;
	case PresetResizeMode::KeepHeight: newSize.x = minSize.x; break;
	case PresetResizeMode::KeepSize:   break;
	}

	anchorPreset = preset;
	anchorMin = mn;
	anchorMax = mx;

	for (int i = 0; i < 2; ++i)
		ComputeAxisOffsets(mn[i], mx[i], newSize[i], margin, offsetMin[i], offsetMax[i]);

	MarkDirty();
}

void RectTransformComponent::SetAnchorPreset(AnchorPreset preset) {
	if (preset == AnchorPreset::Custom) {
		anchorPreset = preset;
		return;
	}
	SetAnchorsAndOffsetsPreset(preset, PresetResizeMode::KeepSize, 0.0f);
}

float RectTransformComponent::GetAnchor(RectSide side) const {
	return AnchorRef(const_cast<RectTransformComponent&>(*this), side);
}

float RectTransformComponent::GetOffset(RectSide side) const {
	return OffsetRef(const_cast<RectTransformComponent&>(*this), side);
}

void RectTransformComponent::SetAnchor(RectSide side, float value, bool keepOffset, bool pushOppositeAnchor) {
	const RectSide opp = Opposite(side);
	const glm::vec2 parentSize = GetParentRect().size;
	const float range = IsHorizontal(side) ? parentSize.x : parentSize.y;

	float& a = AnchorRef(*this, side);
	float& ao = AnchorRef(*this, opp);
	float& o = OffsetRef(*this, side);
	float& oo = OffsetRef(*this, opp);

	const float prevPos = o + a * range;
	const float prevOppPos = oo + ao * range;

	a = value;

	const bool crossed = IsMinSide(side) ? (a > ao) : (a < ao);
	if (crossed) {
		if (pushOppositeAnchor) ao = a;
		else                    a = ao;
	}

	if (!keepOffset) {
		o = prevPos - a * range;
		if (pushOppositeAnchor)
			oo = prevOppPos - ao * range;
	}

	anchorPreset = DetectAnchorPreset();
	MarkDirty();
}

void RectTransformComponent::SetOffset(RectSide side, float value) {
	float& o = OffsetRef(*this, side);
	if (o == value) return;
	o = value;
	MarkDirty();
}

void RectTransformComponent::SetAnchors(glm::vec2 mn, glm::vec2 mx) {
	if (mn == anchorMin && mx == anchorMax) return;
	anchorMin = mn;
	anchorMax = mx;
	anchorPreset = DetectAnchorPreset();
	MarkDirty();
}

void RectTransformComponent::SetOffsets(glm::vec2 mn, glm::vec2 mx) {
	if (mn == offsetMin && mx == offsetMax) return;
	offsetMin = mn;
	offsetMax = mx;
	MarkDirty();
}

void RectTransformComponent::SetMinSize(glm::vec2 ms) {
	ms = glm::max(ms, glm::vec2(0.0f));
	if (ms == minSize) return;
	minSize = ms;
	MarkDirty();
}

void RectTransformComponent::SetAnchoredRect(glm::vec2 center, glm::vec2 size) {
	SetOffsets(center - size * 0.5f, center + size * 0.5f);
}

void RectTransformComponent::SetGrowDirection(GrowDirection horizontal, GrowDirection vertical) {
	if (horizontal == growH && vertical == growV) return;
	growH = horizontal;
	growV = vertical;
	MarkDirty();
}

void RectTransformComponent::ResolveTree(const UiRect& parentRect) {
	Resolve(parentRect);
	ResolveChildren();
}

void RectTransformComponent::ResolveChildren() {
	BoxContainerComponent* box = parent->GetComponent<BoxContainerComponent>();
	if (box && box->IsLayoutActive()) {
		box->Arrange(rect);
		return;
	}
	for (Object* child : parent->children) {
		if (RectTransformComponent* crt = child->GetComponent<RectTransformComponent>())
			crt->ResolveTree(rect);
	}
}

glm::vec2 RectTransformComponent::GetCombinedMinSize() const {
	BoxContainerComponent* box = parent->GetComponent<BoxContainerComponent>();
	if (box && box->IsLayoutActive())
		return glm::max(minSize, box->GetContentMinSize());
	return minSize;
}

bool RectTransformComponent::IsInContainer() const {
	if (!parent || !parent->parent) return false;
	BoxContainerComponent* box = parent->parent->GetComponent<BoxContainerComponent>();
	return box && box->IsLayoutActive();
}

glm::vec2 RectTransformComponent::GetCurrentSize() const {
	if (IsInContainer()) return rect.size;
	return ComputeRect(GetParentRect()).size;
}

void RectTransformComponent::ProcessContainerChildUI() {
	static const char* sizeNames[] = { "Fill", "Shrink Begin", "Shrink Center", "Shrink End" };
	static const int sizeValues[] = { SizeFill, SizeShrinkBegin, SizeShrinkCenter, SizeShrinkEnd };
	static const char* yesNo[] = { "No", "Yes" };

	auto axis = [&](int& flags, const char* sizeLabel, const char* sizeId,
		const char* expandLabel, const char* expandId) {
			int mode = 0;
			for (int i = 0; i < 4; ++i)
				if ((flags & ~SizeExpand) == sizeValues[i]) mode = i;
			int expand = (flags & SizeExpand) ? 1 : 0;

			EditorField::ComboScene(parent, sizeLabel, sizeId, &mode, sizeNames, 4, [&] {
				flags = sizeValues[mode] | (flags & SizeExpand);
				MarkDirty();
				});
			EditorField::ComboScene(parent, expandLabel, expandId, &expand, yesNo, 2, [&] {
				flags = (flags & ~SizeExpand) | (expand ? SizeExpand : 0);
				MarkDirty();
				});
		};

	axis(sizeFlagsH, "Size H ", "##RtSizeH", "Expand H ", "##RtExpH");
	axis(sizeFlagsV, "Size V ", "##RtSizeV", "Expand V ", "##RtExpV");

	EditorField::InputFloatScene(parent, "Stretch Ratio ", "##RtRatio", &stretchRatio, [&] {
		stretchRatio = std::max(stretchRatio, 0.0f);
		MarkDirty();
		}, "%.2f");

	float ms[2] = { minSize.x, minSize.y };
	EditorField::InputFloat2Scene(parent, "Min Size ", "##RtMinSize", ms, [&] {
		SetMinSize(glm::vec2(ms[0], ms[1]));
		});
}

void RectTransformComponent::ProcessInspectorUI() {
	static const char* anchorPresetNames[] = {
		"Custom", "Center", "Top Left", "Top Center", "Top Right",
		"Bottom Left", "Bottom Center", "Bottom Right", "Full Rect",
		"Center Left", "Center Right",
		"Left Wide", "Top Wide", "Right Wide", "Bottom Wide",
		"VCenter Wide", "HCenter Wide"
	};
	static const char* growNames[] = { "Begin", "End", "Both" };

	if (IsInContainer()) { ProcessContainerChildUI(); return; }

	if (!IsStretched()) {
		const glm::vec2 size = offsetMax - offsetMin;
		const glm::vec2 center = (offsetMin + offsetMax) * 0.5f;

		float pos[2] = { center.x, center.y };
		EditorField::InputFloat2Scene(parent, "Position ", "##RtPos", pos, [&] {
			SetAnchoredRect(glm::vec2(pos[0], pos[1]), size);
			});

		float sz[2] = { size.x, size.y };
		EditorField::InputFloat2Scene(parent, "Size ", "##RtSize", sz, [&] {
			SetAnchoredRect(center, glm::max(glm::vec2(sz[0], sz[1]), glm::vec2(0.0f)));
			});

		ImGui::Separator();
	}

	float omn[2] = { offsetMin.x, offsetMin.y };
	EditorField::InputFloat2Scene(parent, "Offset Min (L, T) ", "##RtOffMin", omn, [&] {
		SetOffsets(glm::vec2(omn[0], omn[1]), offsetMax);
		});

	float omx[2] = { offsetMax.x, offsetMax.y };
	EditorField::InputFloat2Scene(parent, "Offset Max (R, B) ", "##RtOffMax", omx, [&] {
		SetOffsets(offsetMin, glm::vec2(omx[0], omx[1]));
		});

	ImGui::Separator();

	int preset = (int)anchorPreset;
	EditorField::ComboScene(parent, "Anchor Preset ", "##AnchorPreset", &preset, anchorPresetNames, 17, [&] {
		SetAnchorPreset((AnchorPreset)preset);
		});

	float amin[2] = { anchorMin.x, anchorMin.y };
	EditorField::InputFloat2Scene(parent, "Anchor Min ", "##RtAnchorMin", amin, [&] {
		SetAnchors(glm::vec2(amin[0], amin[1]), anchorMax);
		}, "%.2f");

	float amax[2] = { anchorMax.x, anchorMax.y };
	EditorField::InputFloat2Scene(parent, "Anchor Max ", "##RtAnchorMax", amax, [&] {
		SetAnchors(anchorMin, glm::vec2(amax[0], amax[1]));
		}, "%.2f");

	ImGui::Separator();

	float ms[2] = { minSize.x, minSize.y };
	EditorField::InputFloat2Scene(parent, "Min Size ", "##RtMinSize", ms, [&] {
		SetMinSize(glm::vec2(ms[0], ms[1]));
		});

	int gh = (int)growH;
	EditorField::ComboScene(parent, "Grow Horizontal ", "##RtGrowH", &gh, growNames, 3, [&] {
		SetGrowDirection((GrowDirection)gh, growV);
		});

	int gv = (int)growV;
	EditorField::ComboScene(parent, "Grow Vertical ", "##RtGrowV", &gv, growNames, 3, [&] {
		SetGrowDirection(growH, (GrowDirection)gv);
		});

	ImGui::Separator();

	if (EditorField::BeginPropertyTable("##RtInfo")) {
		char buf[96];
		std::snprintf(buf, sizeof(buf), "%.0f, %.0f   %.0f x %.0f", rect.pos.x, rect.pos.y, rect.size.x, rect.size.y);
		EditorField::PropertyRow("Rect", buf);
		EditorField::EndPropertyTable();
	}
}

void RectTransformComponent::CopyTo(Object* other) {
	RectTransformComponent* target = other->GetComponent<RectTransformComponent>();
	if (!target) {
		other->AddComponent(std::make_unique<RectTransformComponent>(other));
		target = other->GetComponent<RectTransformComponent>();
	}
	target->SetEnabled(Enabled);
	target->anchorMin = anchorMin;
	target->anchorMax = anchorMax;
	target->offsetMin = offsetMin;
	target->offsetMax = offsetMax;
	target->minSize = minSize;
	target->growH = growH;
	target->growV = growV;
	target->rect = rect;
	target->anchorPreset = anchorPreset;
	target->sizeFlagsH = sizeFlagsH;
	target->sizeFlagsV = sizeFlagsV;
	target->stretchRatio = stretchRatio;
	target->MarkDirty();
}

void RectTransformComponent::Serialize(BinaryWriter& w) {
	Component::Serialize(w);
	w.Write(anchorMin);
	w.Write(anchorMax);
	w.Write(offsetMin);
	w.Write(offsetMax);
	w.Write(minSize);
	w.Write((int)anchorPreset);
	w.Write((int)growH);
	w.Write((int)growV);
	w.Write(sizeFlagsH);
	w.Write(sizeFlagsV);
	w.Write(stretchRatio);
}

void RectTransformComponent::Deserialize(BinaryReader& r) {
	Component::Deserialize(r);
	anchorMin = r.Read<glm::vec2>();
	anchorMax = r.Read<glm::vec2>();
	offsetMin = r.Read<glm::vec2>();
	offsetMax = r.Read<glm::vec2>();
	minSize = r.Read<glm::vec2>();
	anchorPreset = (AnchorPreset)r.Read<int>();
	growH = (GrowDirection)r.Read<int>();
	growV = (GrowDirection)r.Read<int>();
	sizeFlagsH = r.Read<int>();
	sizeFlagsV = r.Read<int>();
	stretchRatio = r.Read<float>();
}