#include "../../../../Header Files/Core/Editor/Windows/Inspector.h"
#include "../../../../Header Files/Core/Editor/EditorManager.h"
#include "../../../../Header Files/Core/Editor/EditorTheme.h"
#include "../../../../Header Files/Core/Editor/EditorField.h"
#include "../../../../Header Files/Components/Components.h"
#include "../../../../Header Files/Core/ResourceManager.h"
#include <numbers>
#include <cctype>
#include <functional>
#include <algorithm>
#include <filesystem>

namespace {
    static ImU32 EyeIconColor(bool isHidden) {
        return ImGui::GetColorU32(isHidden ? ImGuiCol_TextDisabled : ImGuiCol_Text);
    }

    static void DrawEyeIcon(ImDrawList* drawList, ImVec2 center, float size, bool isHidden) {
        ImU32 color = EyeIconColor(isHidden);
        ImU32 bgColor = ImGui::GetColorU32(ImGuiCol_FrameBg);

        float rx = size * 0.52f;
        float ry = size * 0.33f;

        const int segments = 24;
        ImVec2 points[segments];
        for (int i = 0; i < segments; i++) {
            float t = (2.0f * std::numbers::pi * i) / segments;
            points[i] = ImVec2(center.x + rx * cosf(t), center.y + ry * sinf(t));
        }
        drawList->AddConvexPolyFilled(points, segments, color);

        float ringOuterR = ry * 0.62f;
        float ringInnerR = ry * 0.30f;
        drawList->AddCircleFilled(center, ringOuterR, bgColor, 16);
        drawList->AddCircleFilled(center, ringInnerR, color, 16);

        if (isHidden) {
            float lineHalf = size * 0.58f;
            ImVec2 dir(0.82f, 0.57f);
            float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
            dir.x /= len; dir.y /= len;
            ImVec2 p0(center.x - dir.x * lineHalf, center.y + dir.y * lineHalf);
            ImVec2 p1(center.x + dir.x * lineHalf, center.y - dir.y * lineHalf);
            drawList->AddLine(p0, p1, color, size * 0.14f);
        }
    }

    static bool DrawEyeToggleButton(const char* strId, bool isHidden, float size) {
        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImGui::InvisibleButton(strId, ImVec2(size, size));
        bool clicked = ImGui::IsItemClicked();

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (ImGui::IsItemHovered())
            drawList->AddRectFilled(pos, ImVec2(pos.x + size, pos.y + size),
                ImGui::GetColorU32(ImGuiCol_FrameBgHovered), ImGui::GetStyle().FrameRounding);

        ImVec2 center(pos.x + size * 0.5f, pos.y + size * 0.5f);
        DrawEyeIcon(drawList, center, size * 0.9f, isHidden);

        return clicked;
    }

    static bool ContainsNoCase(const char* haystack, const char* needle) {
        std::string h = haystack, n = needle;
        std::transform(h.begin(), h.end(), h.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        std::transform(n.begin(), n.end(), n.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        return h.find(n) != std::string::npos;
    }

    static std::string ToLower(std::string v) {
        std::transform(v.begin(), v.end(), v.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        return v;
    }

    static bool StartsWithNoCase(const std::string& text, const std::string& prefix) {
        return ToLower(text).rfind(ToLower(prefix), 0) == 0;
    }

    static void FinishAdd(char* searchBuf) {
        EngineManager::getInstance().SceneChangeEvent();
        searchBuf[0] = '\0';
        ImGui::CloseCurrentPopup();
    }

    template<typename T, typename... Args>
    static void AddComponentTo(Object* o, Args&&... args) {
        EditorManager::getInstance().BeginEdit({ o });
        auto comp = std::make_unique<T>(o, std::forward<Args>(args)...);
        T* raw = comp.get();
        o->AddComponent(std::move(comp));
        raw->Activate();
        EditorManager::getInstance().EndEdit({ o });
    }

    static const char* ExistingBodyType(Object* o) {
        if (o->HasComponent<RigidBodyComponent>()) return "Rigid Body";
        if (o->HasComponent<SoftBodyComponent>())  return "Soft Body";
        if (o->HasComponent<FluidComponent>())     return "Fluid";
        if (o->HasComponent<GasComponent>())       return "Gas";
        return nullptr;
    }

    template<typename... Ts>
    static bool IsAnyOf(const Component* c) {
        return ((dynamic_cast<const Ts*>(c) != nullptr) || ...);
    }

    // All UI component need to be added here
    static bool NeedsRectTransform(const Component* c) {
        return IsAnyOf<CanvasComponent, TextComponent, PanelComponent, ButtonComponent, BoxContainerComponent>(c);
    }

    static std::vector<int> RectDependents(Object* o) {
        std::vector<int> out;
        for (int i = 0; i < static_cast<int>(o->components.size()); i++)
            if (NeedsRectTransform(o->components[i].get())) out.push_back(i);
        return out;
    }

    static void RemoveRectTransformAndDependents(Object* o) {
        EditorManager::getInstance().BeginEdit({ o });

        std::vector<int> deps = RectDependents(o);
        for (auto it = deps.rbegin(); it != deps.rend(); ++it)
            o->RemoveComponent(*it);

        for (int i = 0; i < static_cast<int>(o->components.size()); i++) {
            if (dynamic_cast<RectTransformComponent*>(o->components[i].get())) {
                o->RemoveComponent(i);
                break;
            }
        }

        EditorManager::getInstance().EndEdit({ o });
    }

    using BlockRule = std::function<std::string(Object*)>;

    template<typename T>
    static BlockRule BlockedBy(const char* blockerName, const char* why) {
        return [blockerName, why](Object* o) -> std::string {
            if (!o->HasComponent<T>()) return "";
            return std::string("This object has a ") + blockerName + ".\n" + why +
                "\nRemove the " + blockerName + " first.";
            };
    }

    template<typename T>
    static BlockRule Required(const char* requireName, const char* why) {
        return [requireName, why](Object* o) -> std::string {
            if (o->HasComponent<T>()) return "";
            return std::string("This component require ") + requireName + ".\n" + why +
                "\nAdd " + requireName + " first.";
            };
    }

    static std::string OnlyOneBody(Object* o) {
        const char* existing = ExistingBodyType(o);
        if (!existing) return "";
        return std::string("This object already has a ") + existing + ".\n" +
            "Only one body type is allowed per object.\nRemove it first.";
    }

    static std::vector<BlockRule> FluidGasRules() {
        return {
            OnlyOneBody,
            BlockedBy<ConstraintComponent>("Constraint Component",
                "Constraints are not supported on fluids or gases."),
            BlockedBy<FractureComponent>("Fracture Component",
                "Fracture only works on rigid or static bodies."),
			BlockedBy<RectTransformComponent>("Rect Transform Component",
				""),
        };
    }

    static std::string NoWorldComponents(Object* o) {
        const char* w =
            o->HasComponent<RenderComponent>() ? "Render Component" :
            o->HasComponent<CameraComponent>() ? "Camera Component" :
            o->HasComponent<AudioComponent>() ? "Audio Component" :
            o->HasComponent<RigidBodyComponent>() ? "Rigid Body Component" :
            o->HasComponent<SoftBodyComponent>() ? "Soft Body Component" :
            o->HasComponent<CollisionComponent>() ? "Collision Component" :
            o->HasComponent<ConstraintComponent>() ? "Constraint Component" :
            o->HasComponent<FractureComponent>() ? "Fracture Component" :
            o->HasComponent<FluidComponent>() ? "Fluid Component" :
            o->HasComponent<GasComponent>() ? "Gas Component" :
            o->HasComponent<AgentComponent>() ? "Agent Component" : nullptr;
        if (!w) return "";
        return std::string("This object has a ") + w + ".\n"
            "UI objects use a Rect Transform instead of a Transform.\nRemove it first.";
    }

    struct ComponentEntry {
        std::string label;
        std::function<bool(Object*)> available;
        std::function<void(Object*)> add;
        std::vector<BlockRule> blockRules = {};

        std::string BlockedReason(Object* o) const {
            for (const BlockRule& rule : blockRules) {
                std::string why = rule(o);
                if (!why.empty())
                    return "Cannot add " + label + ":\n" + why;
            }
            return "";
        }
    };

    template<typename T>
    static ComponentEntry SimpleEntry(const char* label, std::vector<BlockRule> rules = {}) {
        return { label,
            [](Object* o) { return !o->HasComponent<T>(); },
            [](Object* o) { AddComponentTo<T>(o); },
            std::move(rules) };
    }

    static const std::vector<ComponentEntry>& ComponentRegistry() {
        static const std::vector<ComponentEntry> entries = {
            { "Render Component",
              [](Object* o) { return !o->HasComponent<RenderComponent>(); },
              [](Object* o) { AddComponentTo<RenderComponent>(o, std::vector<float>{}, o->shader, ""); }, 
            {BlockedBy<RectTransformComponent>("Rect Transform Component",
                ""),}},

            SimpleEntry<CameraComponent>("Camera Component", {BlockedBy<RectTransformComponent>("Rect Transform Component",
                ""),}),
            SimpleEntry<AudioComponent>("Audio Component", {BlockedBy<RectTransformComponent>("Rect Transform Component",
                ""),}),

            SimpleEntry<RigidBodyComponent>("Rigid Body Component", {
                OnlyOneBody,
                BlockedBy<RectTransformComponent>("Rect Transform Component", ""),
            }),

            SimpleEntry<SoftBodyComponent>("Soft Body Component", {
                OnlyOneBody,
                BlockedBy<FractureComponent>("Fracture Component",
                    "Fracture only works on rigid or static bodies."),
				BlockedBy<RectTransformComponent>("Rect Transform Component", ""),
            }),

            SimpleEntry<CollisionComponent>("Collision Component", {BlockedBy<RectTransformComponent>("Rect Transform Component",
                ""),}),

            SimpleEntry<ConstraintComponent>("Constraint Component", {
                BlockedBy<FluidComponent>("Fluid Component",
                    "Constraints only work with rigid and soft bodies."),
                BlockedBy<GasComponent>("Gas Component",
                    "Constraints only work with rigid and soft bodies."),
                BlockedBy<RectTransformComponent>("Rect Transform Component", ""),
            }),

            SimpleEntry<FractureComponent>("Fracture Component", {
                BlockedBy<SoftBodyComponent>("Soft Body Component",
                    "Fracture only works on rigid or static bodies."),
                BlockedBy<FluidComponent>("Fluid Component",
                    "Fracture only works on rigid or static bodies."),
                BlockedBy<GasComponent>("Gas Component",
                    "Fracture only works on rigid or static bodies."),
                BlockedBy<RectTransformComponent>("Rect Transform Component", ""),
            }),

            SimpleEntry<FluidComponent>("Fluid Component", FluidGasRules()),
            SimpleEntry<GasComponent>("Gas Component", FluidGasRules()),

            SimpleEntry<CanvasComponent>("Canvas Component", {Required<RectTransformComponent>("Rect Transform Component", "All GUI elements needs Rect Transform")}),
            SimpleEntry<RectTransformComponent>("Rect Transform Component", { NoWorldComponents }),
            SimpleEntry<TextComponent>("Text Component", { Required<RectTransformComponent>("Rect Transform Component", "All GUI elements needs Rect Transform.") }),
			SimpleEntry<PanelComponent>("Panel Component", { Required<RectTransformComponent>("Rect Transform Component", "All GUI elements needs Rect Transform.") }),
            SimpleEntry<ButtonComponent>("Button Component", { Required<RectTransformComponent>("Rect Transform Component", "All GUI elements needs Rect Transform.") }),
			SimpleEntry<BoxContainerComponent>("Box Container Component",{ Required<RectTransformComponent>("Rect Transform Component", "All GUI elements needs Rect Transform.") }),

            { "Agent Component",
              [](Object* o) { return !o->HasComponent<AgentComponent>() && PackageManager::getInstance().IsPackageInstalled("rl"); },
              [](Object* o) { AddComponentTo<AgentComponent>(o); },
            {BlockedBy<RectTransformComponent>("Rect Transform Component",
                ""),}},
        };
        return entries;
    }

    struct Candidate {
        std::string key;
        std::string label;
        std::string subtitle;
        std::function<void()> add;
        std::string blocked;   
    };

    static std::vector<std::string> s_recentAdds;
    static constexpr size_t kMaxRecents = 5;

    static void PushRecent(const std::string& key) {
        s_recentAdds.erase(std::remove(s_recentAdds.begin(), s_recentAdds.end(), key), s_recentAdds.end());
        s_recentAdds.insert(s_recentAdds.begin(), key);
        if (s_recentAdds.size() > kMaxRecents) s_recentAdds.resize(kMaxRecents);
    }

    static bool DrawCandidateRow(const Candidate& c) {
        const bool blocked = !c.blocked.empty();
        const ImVec4 blockedCol(0.95f, 0.65f, 0.25f, 1.0f);  

        ImGui::PushID(c.key.c_str());
        bool clicked = ImGui::Selectable("##row", false, blocked ? ImGuiSelectableFlags_Disabled : 0);
        if (blocked && ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
            ImGui::SetTooltip("%s", c.blocked.c_str());

        ImVec2 min = ImGui::GetItemRectMin();
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddText(min, blocked ? ImGui::GetColorU32(blockedCol) : ImGui::GetColorU32(ImGuiCol_Text),
            c.label.c_str());
        if (!c.subtitle.empty()) {
            float x = min.x + ImGui::CalcTextSize(c.label.c_str()).x + ImGui::GetStyle().ItemSpacing.x;
            std::string sub = "(" + c.subtitle + ")";
            dl->AddText(ImVec2(x, min.y), ImGui::GetColorU32(ImGuiCol_TextDisabled), sub.c_str());
        }
        ImGui::PopID();
        return clicked && !blocked;
    }
}

Inspector::Inspector(std::string name) : EditorWindow(name) {
    
}

void Inspector::ProcessWindow() {
    if (hidden) return;

    ImGui::SetNextWindowPos(ImVec2(1510, 150), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(400, 880), ImGuiCond_FirstUseEver);

    EditorTheme::ApplyDockClass();
    ImGui::Begin(name.c_str());

    if (EditorManager::getInstance().selectedObject != nullptr) {
        Object* selected = EditorManager::getInstance().selectedObject;

        char objectNameBuffer[256];
#if defined(_MSC_VER)
        strcpy_s(objectNameBuffer, selected->name.c_str());
#else
        strncpy(objectNameBuffer, selected->name.c_str(), sizeof(objectNameBuffer) - 1);
        objectNameBuffer[sizeof(objectNameBuffer) - 1] = '\0';
#endif
        const float eyeIconSize = ImGui::GetFrameHeight();
        const float itemSpacing = ImGui::GetStyle().ItemSpacing.x;

        bool boldPushed = EditorTheme::PushBold();
        ImGui::SetNextItemWidth(-(eyeIconSize + itemSpacing));
        if (ImGui::InputTextWithHint("##ObjectName", "Object name", objectNameBuffer, sizeof(objectNameBuffer))) {
            selected->name = std::string(objectNameBuffer);
            EngineManager::getInstance().SceneChangeEvent();
        }
        EditorTheme::PopBold(boldPushed);

        if (ImGui::IsItemDeactivatedAfterEdit()) {
            std::string desiredName = selected->name.empty() ? "Object" : selected->name;
            selected->name = ObjectManager::getInstance().GenerateUniqueName(desiredName, selected);
            EngineManager::getInstance().SceneChangeEvent();
        }

        ImGui::SameLine();
        if (DrawEyeToggleButton("##InspectorEyeToggle", selected->hidden, eyeIconSize)) {
            if (selected->hidden) selected->Show();
            else selected->Hide();
            EngineManager::getInstance().SceneChangeEvent();
        }

        ImGui::Spacing();

        int pendingRemoval = -1;
        int pendingMoveFrom = -1;
        int pendingMoveTo = -1;

        for (int i = 0; i < static_cast<int>(selected->components.size()); i++)
        {
            auto* component = selected->components[i].get();
            if (component->Hidden) continue;

            ImGui::PushID(i);

            const float removeButtonWidth = ImGui::GetFrameHeight();
            const float checkboxWidth = ImGui::GetFrameHeight();
            const float spacing = ImGui::GetStyle().ItemSpacing.x;
            const float availWidth = ImGui::GetContentRegionAvail().x;

            ImGuiTreeNodeFlags flags =
                ImGuiTreeNodeFlags_AllowOverlap |
                ImGuiTreeNodeFlags_FramePadding |
                ImGuiTreeNodeFlags_DefaultOpen |
                ImGuiTreeNodeFlags_SpanAvailWidth |
                ImGuiTreeNodeFlags_OpenOnArrow |
                ImGuiTreeNodeFlags_Framed;

            std::string displayName = component->Name;
            ScriptComponent* script = dynamic_cast<ScriptComponent*>(component);
            if (script) {
                displayName = script->GetDisplayName();
                if (displayName == "") displayName = "Unknown script";
            }

            bool headerBold = EditorTheme::PushBold();
            bool nodeOpen = ImGui::TreeNodeEx("##compnode", flags, "%s", displayName.c_str());
            EditorTheme::PopBold(headerBold);

            // Drag the header to reorder (Transform is fixed at the top)
            const bool isTransform = dynamic_cast<TransformComponent*>(component) != nullptr;

            if (!isTransform && ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceNoHoldToOpenOthers)) {
                ImGui::SetDragDropPayload("INSPECTOR_COMPONENT", &i, sizeof(int));
                ImGui::TextUnformatted(displayName.c_str());
                ImGui::EndDragDropSource();
            }

            if (!isTransform && ImGui::BeginDragDropTarget()) {
                const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("INSPECTOR_COMPONENT",
                    ImGuiDragDropFlags_AcceptBeforeDelivery | ImGuiDragDropFlags_AcceptNoDrawDefaultRect);
                if (payload) {
                    const int from = *static_cast<const int*>(payload->Data);
                    if (from != i) {
                        const ImVec2 mn = ImGui::GetItemRectMin();
                        const ImVec2 mx = ImGui::GetItemRectMax();
                        const float y = from < i ? mx.y : mn.y;
                        ImGui::GetWindowDrawList()->AddLine(ImVec2(mn.x, y), ImVec2(mx.x, y),
                            ImGui::GetColorU32(EditorTheme::Accent()), 2.0f);

                        if (payload->IsDelivery()) {
                            pendingMoveFrom = from;
                            pendingMoveTo = i;
                        }
                    }
                }
                ImGui::EndDragDropTarget();
            }

            if (component->CanDisable) {
                ImGui::SameLine(availWidth - removeButtonWidth - spacing - checkboxWidth);
                EditorField::CheckboxScene(selected, nullptr, "##enabled", &component->Enabled, [&] {
                    component->SetEnabled(component->Enabled);
                    });
            }

            if (component->CanRemove) {
                ImGui::SameLine(availWidth - removeButtonWidth);
                if (EditorField::CloseButton("##remove"))
                    pendingRemoval = i;
            }

            if (nodeOpen) {
                ImGui::Spacing();
                ImGui::Indent();
                component->ProcessInspectorUI();
                ImGui::Unindent();
                ImGui::Spacing();
                ImGui::TreePop();
            }

            ImGui::PopID();
            ImGui::Spacing();
        }

        if (pendingRemoval != -1) {
            Component* target = selected->components[pendingRemoval].get();
            const bool isRect = dynamic_cast<RectTransformComponent*>(target) != nullptr;

            if (isRect && !RectDependents(selected).empty()) {
                ImGui::OpenPopup("Remove Rect Transform?");   
            }
            else {
                EditorManager::getInstance().BeginEdit({ selected });
                selected->RemoveComponent(pendingRemoval);
                EditorManager::getInstance().EndEdit({ selected });
                EngineManager::getInstance().SceneChangeEvent();
            }
        }
        else if (pendingMoveFrom != -1 && pendingMoveTo != -1 && pendingMoveFrom != pendingMoveTo) {
            EditorManager::getInstance().BeginEdit({ selected });
            auto moved = std::move(selected->components[pendingMoveFrom]);
            selected->components.erase(selected->components.begin() + pendingMoveFrom);
            selected->components.insert(selected->components.begin() + pendingMoveTo, std::move(moved));
            EditorManager::getInstance().EndEdit({ selected });
            EngineManager::getInstance().SceneChangeEvent();
        }

        const ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        ImGui::SetNextWindowPos(center, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(340.0f, 0.0f), ImGuiCond_Always); 

        if (ImGui::BeginPopupModal("Remove Rect Transform?", nullptr,
            ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {

            ImGui::TextColored(ImVec4(0.95f, 0.65f, 0.25f, 1.0f),
                "These components need a Rect Transform:");
            ImGui::Spacing();
            for (int idx : RectDependents(selected))
                ImGui::BulletText("%s", selected->components[idx]->Name.c_str());

            ImGui::Spacing();
            ImGui::TextWrapped("Removing the Rect Transform will also remove everything listed above.");
            ImGui::Spacing();

            if (ImGui::Button("Remove All", ImVec2(120, 0))) {
                RemoveRectTransformAndDependents(selected);
                EngineManager::getInstance().SceneChangeEvent();
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(120, 0)) || ImGui::IsKeyPressed(ImGuiKey_Escape))
                ImGui::CloseCurrentPopup();

            ImGui::EndPopup();
        }

        ImGui::Dummy(ImVec2(0.0f, 6.0f));

        const float buttonWidth = 200.0f;
        ImGui::SetCursorPosX((ImGui::GetContentRegionAvail().x - buttonWidth) * 0.5f + ImGui::GetCursorPosX());
        bool addBold = EditorTheme::PushBold();
        bool openAdd = ImGui::Button("+  Add Component", ImVec2(buttonWidth, 0));
        EditorTheme::PopBold(addBold);
        const ImVec2 buttonMin = ImGui::GetItemRectMin();
        const ImVec2 buttonMax = ImGui::GetItemRectMax();
        if (openAdd)
            ImGui::OpenPopup("Add Component");

        ImGui::SetNextWindowPos(ImVec2(buttonMin.x - 80.0f, buttonMin.y - 4.0f), ImGuiCond_Always, ImVec2(0.0f, 1.0f));
        ImGui::SetNextWindowSize(ImVec2(360.0f, 0.0f));
        if (ImGui::BeginPopup("Add Component", ImGuiWindowFlags_NoSavedSettings))
        {
            if (ImGui::IsWindowAppearing())
                ImGui::SetKeyboardFocusHere();

            ImGui::SetNextItemWidth(-1);
            bool enterPressed = ImGui::InputTextWithHint("##search", "Search components and scripts...",
                m_SearchBuffer, sizeof(m_SearchBuffer), ImGuiInputTextFlags_EnterReturnsTrue);
            const std::string search = m_SearchBuffer;

            ImGui::Spacing();

            std::vector<Candidate> all;
            for (const ComponentEntry& e : ComponentRegistry()) {
                if (!e.available(selected)) continue;
                const ComponentEntry* ep = &e;
                std::string reason = e.BlockedReason(selected);  
                all.push_back({ "c:" + e.label, e.label, "", [ep, selected] { ep->add(selected); }, reason });
            }

            for (const std::string& scriptPath : ScriptManager::getInstance().registeredScripts) {
                bool alreadyAttached = false;
                for (auto& comp : selected->components) {
                    ScriptComponent* sc = dynamic_cast<ScriptComponent*>(comp.get());
                    if (sc && sc->sourcePath == scriptPath) { alreadyAttached = true; break; }
                }
                if (alreadyAttached) continue;

                std::string relative = scriptPath;
                if (relative.rfind("res://", 0) == 0) relative.erase(0, 6);

                all.push_back({ "s:" + scriptPath,
                    std::filesystem::path(scriptPath).stem().string(),
                    relative,
                    [selected, scriptPath] { AddComponentTo<ScriptComponent>(selected, scriptPath); } });
            }

            std::vector<const Candidate*> shown;
            if (search.empty()) {
                for (const std::string& key : s_recentAdds)
                    for (const Candidate& c : all)
                        if (c.key == key) { shown.push_back(&c); break; }
            }
            else {
                for (const Candidate& c : all)
                    if (ContainsNoCase(c.label.c_str(), search.c_str()) ||
                        (!c.subtitle.empty() && ContainsNoCase(c.subtitle.c_str(), search.c_str())))
                        shown.push_back(&c);

                std::stable_partition(shown.begin(), shown.end(),
                    [&](const Candidate* c) { return StartsWithNoCase(c->label, search); });
            }

            std::stable_partition(shown.begin(), shown.end(),
                [](const Candidate* c) { return c->blocked.empty(); });

            const Candidate* picked = nullptr;
            if (shown.empty()) {
                ImGui::TextDisabled(search.empty() ? "Type to search components and scripts" : "No results");
            }
            else {
                for (const Candidate* c : shown)
                    if (DrawCandidateRow(*c)) picked = c;
                if (enterPressed && shown[0]->blocked.empty()) picked = shown[0];
            }

            if (picked) {
                const std::string key = picked->key;
                picked->add();
                PushRecent(key);
                FinishAdd(m_SearchBuffer);
            }

            ImGui::EndPopup();
        }
    }
    else if (!EditorManager::getInstance().selectedAssetPath.empty()) {
        EditorManager& em = EditorManager::getInstance();
        if (Resource* res = ResourceManager::getInstance().GetResource(em.selectedAssetPath)) {
            res->ProcessInspectorUI();
        }
        else {
            ImGui::TextDisabled("File no longer exists:");
            ImGui::TextWrapped("%s", em.selectedAssetPath.c_str());
            if (ImGui::Button("Clear")) em.selectedAssetPath.clear();
        }
    }

    ImGui::Dummy(ImVec2(0.0f, 50.0f));
    ImGui::End();}
