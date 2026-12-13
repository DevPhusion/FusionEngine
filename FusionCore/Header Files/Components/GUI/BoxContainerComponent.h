#pragma once
#include "../Component.h"
#include "../../Objects/Object.h"
#include "RectTransformComponent.h"
#include <glm/glm.hpp>
#include <vector>

class BoxContainerComponent : public ComponentBase<BoxContainerComponent> {
public:
	enum class Direction { Horizontal = 0, Vertical = 1 };
	enum class Alignment { Begin = 0, Center = 1, End = 2 };

	BoxContainerComponent(Object* parent);

	Direction direction = Direction::Horizontal;
	Alignment alignment = Alignment::Begin;   
	float separation = 4.0f;

	void Activate() override;
	void OnDelete() override;
	void ProcessInspectorUI() override;
	void CopyTo(Object* other) override;
	void Serialize(BinaryWriter& w) override;
	void Deserialize(BinaryReader& r) override;

	bool IsLayoutActive() const { return Enabled; }
	glm::vec2 GetContentMinSize() const;
	void Arrange(const UiRect& area);

private:
	std::vector<RectTransformComponent*> LayoutChildren() const;
};