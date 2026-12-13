#include "../../../Header Files/Components/GUI/BoxContainerComponent.h"
#include "../../../Header Files/Core/Editor/EditorField.h"
#include <imgui/imgui.h>
#include <algorithm>

BoxContainerComponent::BoxContainerComponent(Object* parent) : ComponentBase<BoxContainerComponent>(parent) {
	Name = "Box Container Component";
}

void BoxContainerComponent::Activate() {
	Component::Activate();
	if (!parent->GetComponent<RectTransformComponent>())
		parent->AddComponent(std::make_unique<RectTransformComponent>(parent));
}

void BoxContainerComponent::OnDelete() {
}

std::vector<RectTransformComponent*> BoxContainerComponent::LayoutChildren() const {
	std::vector<RectTransformComponent*> out;
	for (Object* child : parent->children) {
		if (child->hidden) continue;
		if (RectTransformComponent* rt = child->GetComponent<RectTransformComponent>())
			out.push_back(rt);
	}
	return out;
}

glm::vec2 BoxContainerComponent::GetContentMinSize() const {
	const int main = direction == Direction::Horizontal ? 0 : 1;
	const int cross = 1 - main;

	glm::vec2 result(0.0f);
	const auto children = LayoutChildren();
	for (const RectTransformComponent* rt : children) {
		const glm::vec2 m = rt->GetCombinedMinSize();
		result[main] += m[main];
		result[cross] = std::max(result[cross], m[cross]);
	}
	if (children.size() > 1)
		result[main] += separation * (float)(children.size() - 1);
	return result;
}

void BoxContainerComponent::Arrange(const UiRect& area) {
	const int main = direction == Direction::Horizontal ? 0 : 1;
	const int cross = 1 - main;

	struct Item {
		RectTransformComponent* rt;
		glm::vec2 min;
		int flags[2];
		float slot;
		bool stretching;
	};

	std::vector<Item> items;
	for (RectTransformComponent* rt : LayoutChildren()) {
		const glm::vec2 m = rt->GetCombinedMinSize();
		const int mainFlags = main == 0 ? rt->sizeFlagsH : rt->sizeFlagsV;
		const bool expands = (mainFlags & SizeExpand) && rt->stretchRatio > 0.0f;
		items.push_back({ rt, m,{ rt->sizeFlagsH, rt->sizeFlagsV }, m[main], expands });
	}
	if (items.empty()) return;

	const float totalSep = separation * (float)(items.size() - 1);

	// Space left for expanding children after separators and fixed children.
	float available = area.size[main] - totalSep;
	for (const Item& it : items)
		if (!it.stretching) available -= it.slot;

	// Share by stretch ratio. A child whose share is below its minimum is
	// pinned at the minimum and the remaining space is shared again.
	bool retry = true;
	while (retry) {
		retry = false;
		float ratioSum = 0.0f;
		for (const Item& it : items)
			if (it.stretching) ratioSum += it.rt->stretchRatio;

		for (Item& it : items) {
			if (!it.stretching) continue;
			const float share = std::max(available, 0.0f) * it.rt->stretchRatio / ratioSum;
			if (share < it.min[main]) {
				it.stretching = false;
				it.slot = it.min[main];
				available -= it.slot;
				retry = true;
				break;
			}
			it.slot = share;
		}
	}

	float used = totalSep;
	for (const Item& it : items) used += it.slot;
	const float leftover = std::max(area.size[main] - used, 0.0f);

	float cursor = area.pos[main];
	if (alignment == Alignment::Center)   cursor += leftover * 0.5f;
	else if (alignment == Alignment::End) cursor += leftover;

	auto place = [](float start, float length, float minLen, int flags, float& pos, float& size) {
		if (flags & SizeFill) {
			pos = start;
			size = std::max(length, minLen);
			return;
		}
		size = minLen;
		pos = start;
		if (flags & SizeShrinkCenter)   pos += (length - minLen) * 0.5f;
		else if (flags & SizeShrinkEnd) pos += length - minLen;
		};

	for (const Item& it : items) {
		UiRect r;
		place(cursor, it.slot, it.min[main], it.flags[main], r.pos[main], r.size[main]);
		place(area.pos[cross], area.size[cross], it.min[cross], it.flags[cross], r.pos[cross], r.size[cross]);
		it.rt->ResolveAs(r);
		cursor += it.slot + separation;
	}
}

void BoxContainerComponent::ProcessInspectorUI() {
	static const char* dirNames[] = { "Horizontal (HBox)", "Vertical (VBox)" };
	static const char* alignNames[] = { "Begin", "Center", "End" };

	int dir = (int)direction;
	EditorField::ComboScene(parent, "Direction ", "##BoxDir", &dir, dirNames, 2, [&] {
		direction = (Direction)dir;
		});

	int al = (int)alignment;
	EditorField::ComboScene(parent, "Alignment ", "##BoxAlign", &al, alignNames, 3, [&] {
		alignment = (Alignment)al;
		});

	EditorField::InputFloatScene(parent, "Separation ", "##BoxSep", &separation, [&] {
		separation = std::max(separation, 0.0f);
		}, "%.1f");
}

void BoxContainerComponent::CopyTo(Object* other) {
	BoxContainerComponent* target = other->GetComponent<BoxContainerComponent>();
	if (!target) {
		other->AddComponent(std::make_unique<BoxContainerComponent>(other));
		target = other->GetComponent<BoxContainerComponent>();
	}
	target->SetEnabled(Enabled);
	target->direction = direction;
	target->alignment = alignment;
	target->separation = separation;
}

void BoxContainerComponent::Serialize(BinaryWriter& w) {
	Component::Serialize(w);
	w.Write((int)direction);
	w.Write((int)alignment);
	w.Write(separation);
}

void BoxContainerComponent::Deserialize(BinaryReader& r) {
	Component::Deserialize(r);
	direction = (Direction)r.Read<int>();
	alignment = (Alignment)r.Read<int>();
	separation = r.Read<float>();
}