#define NOMINMAX
#include "../../../Header Files/Core/Scripting/PyBindings.h"
#include "../../../Header Files/Core/Files/Export/ExportPackageReader.h"
#include "../../../Header Files/Core/Editor/Windows/Console.h"
#include "../../../Header Files/Components/Components.h"
#include "../../../Header Files/Core/Files/FileManager.h"
#include "../../../Header Files/Core/ObjectManager.h"
#include "../../../Header Files/Core/Physics/Constraint/PGSConstraint/Constraints.h"
#include "../../../Header Files/Core/Editor/HeadlessMonitor.h"
#include <pybind11/stl.h>
#include <pybind11/operators.h>  
#include <glm/glm.hpp>
#include <sstream>
#include <numbers>

namespace {
	bool IsIntOrFloat(const py::object& v) {
		if (py::isinstance<py::bool_>(v)) return false;
		return py::isinstance<py::int_>(v) || py::isinstance<py::float_>(v);
	}

	bool IsNumericOrVector(const py::object& v) {
		return IsIntOrFloat(v) || py::isinstance<glm::vec2>(v)
			|| py::isinstance<glm::vec3>(v) || py::isinstance<glm::vec4>(v);
	}

	bool IsColorVector(const py::object& v) {
		return py::isinstance<glm::vec3>(v) || py::isinstance<glm::vec4>(v);
	}

	std::string PyTypeName(const py::object& v) {
		return py::str(py::type::of(v).attr("__name__")).cast<std::string>();
	}

	void RegisterMathBindings(py::module_& m) {
		py::class_<glm::vec2>(m, "Vector2")
			.def(py::init<>())
			.def(py::init<float, float>(), py::arg("x"), py::arg("y"))
			.def(py::init<float>(), py::arg("scalar"))
			.def_readwrite("x", &glm::vec2::x)
			.def_readwrite("y", &glm::vec2::y)

			.def(py::self + py::self)
			.def(py::self - py::self)
			.def(py::self * py::self)
			.def(py::self * float())
			.def(float() * py::self)
			.def(py::self / float())
			.def(-py::self)
			.def(py::self == py::self)
			.def(py::self != py::self)

			.def("length", [](const glm::vec2& v) { return glm::length(v);})
			.def("normalize", [](const glm::vec2& v) { return glm::normalize(v); })
			.def("dot", [](const glm::vec2& a, const glm::vec2& b) {return glm::dot(a, b);})
			.def_static("lerp", [](const glm::vec2& a, const glm::vec2& b, float t) {
			return glm::mix(a, b, t);
				}, py::arg("a"), py::arg("b"), py::arg("t"),
					"Linearly interpolate between a and b (t=0 -> a, t=1 -> b), e.g. Vector2.lerp(start, end, 0.5)")
			.def("__repr__", [](const glm::vec2& v) {
			std::ostringstream ss;
			ss << "Vector2(" << v.x << ", " << v.y << ")";
			return ss.str();
				})
			.def("__len__", [](const glm::vec2&) { return 2; })
			.def("__getitem__", [](const glm::vec2& v, int i) {
			if (i < 0 || i > 1) throw py::index_error();
			return v[i];
				})
			.def("__setitem__", [](glm::vec2& v, int i, float val) {
			if (i < 0 || i > 1) throw py::index_error();
			v[i] = val;
				});

		py::class_<glm::vec3>(m, "Vector3")
			.def(py::init<>())
			.def(py::init<float, float, float>(), py::arg("x"), py::arg("y"), py::arg("z"))
			.def(py::init<float>(), py::arg("scalar"))
			.def_readwrite("x", &glm::vec3::x)
			.def_readwrite("y", &glm::vec3::y)
			.def_readwrite("z", &glm::vec3::z)

			.def(py::self + py::self)
			.def(py::self - py::self)
			.def(py::self * py::self)
			.def(py::self * float())
			.def(float() * py::self)
			.def(py::self / float())
			.def(-py::self)
			.def(py::self == py::self)
			.def(py::self != py::self)

			.def("length", [](const glm::vec3& v) { return glm::length(v); })
			.def("normalized", [](const glm::vec3& v) { return glm::normalize(v); })
			.def("dot", [](const glm::vec3& a, const glm::vec3& b) { return glm::dot(a, b); })
			.def("cross", [](const glm::vec3& a, const glm::vec3& b) { return glm::cross(a, b); })
			.def_static("lerp", [](const glm::vec3& a, const glm::vec3& b, float t) {
			return glm::mix(a, b, t);
				}, py::arg("a"), py::arg("b"), py::arg("t"),
					"Linearly interpolate between a and b (t=0 -> a, t=1 -> b), e.g. Vector3.lerp(start, end, 0.5)")

			.def("__repr__", [](const glm::vec3& v) {
			std::ostringstream ss;
			ss << "Vector3(" << v.x << ", " << v.y << ", " << v.z << ")";
			return ss.str();
				})
			.def("__len__", [](const glm::vec3&) { return 3; })
			.def("__getitem__", [](const glm::vec3& v, int i) {
			if (i < 0 || i > 2) throw py::index_error();
			return v[i];
				})
			.def("__setitem__", [](glm::vec3& v, int i, float val) {
			if (i < 0 || i > 2) throw py::index_error();
			v[i] = val;
				});

		py::class_<glm::vec4>(m, "Vector4")
			.def(py::init<>())
			.def(py::init<float, float, float, float>(), py::arg("x"), py::arg("y"), py::arg("z"), py::arg("w"))
			.def(py::init<float>(), py::arg("scalar"))
			.def_readwrite("x", &glm::vec4::x)
			.def_readwrite("y", &glm::vec4::y)
			.def_readwrite("z", &glm::vec4::z)
			.def_readwrite("w", &glm::vec4::w)

			.def_readwrite("r", &glm::vec4::r)
			.def_readwrite("g", &glm::vec4::g)
			.def_readwrite("b", &glm::vec4::b)
			.def_readwrite("a", &glm::vec4::a)

			.def(py::self + py::self)
			.def(py::self - py::self)
			.def(py::self * py::self)
			.def(py::self * float())
			.def(float() * py::self)
			.def(py::self / float())
			.def(-py::self)
			.def(py::self == py::self)
			.def(py::self != py::self)

			.def("length", [](const glm::vec4& v) { return glm::length(v); })
			.def("normalized", [](const glm::vec4& v) { return glm::normalize(v); })
			.def("dot", [](const glm::vec4& a, const glm::vec4& b) { return glm::dot(a, b); })
			.def_static("lerp", [](const glm::vec4& a, const glm::vec4& b, float t) {
			return glm::mix(a, b, t);
				}, py::arg("a"), py::arg("b"), py::arg("t"),
					"Linearly interpolate between a and b (t=0 -> a, t=1 -> b), e.g. Vector4.lerp(start, end, 0.5)")

			.def("__repr__", [](const glm::vec4& v) {
			std::ostringstream ss;
			ss << "Vector4(" << v.x << ", " << v.y << ", " << v.z << ", " << v.w << ")";
			return ss.str();
				})
			.def("__len__", [](const glm::vec4&) { return 4; })
			.def("__getitem__", [](const glm::vec4& v, int i) {
			if (i < 0 || i > 3) throw py::index_error();
			return v[i];
				})
			.def("__setitem__", [](glm::vec4& v, int i, float val) {
			if (i < 0 || i > 3) throw py::index_error();
			v[i] = val;
				});

		m.def("lerp", [](float a, float b, float t) {
			return glm::mix(a, b, t);
			}, py::arg("a"), py::arg("b"), py::arg("t"),
				"Linearly interpolate between two floats (t=0 -> a, t=1 -> b)");
	}

	void RegisterInputBindings(py::module_& m) {
		py::class_<InputManager> inputClass(m, "Input");

		inputClass
			.def_static("is_key_pressed", [](int key) {
			return InputManager::getInstance().IsKeyPressed(key);
				}, py::arg("key"),
					"True every frame the key is held down")
			.def_static("is_key_just_pressed", [](int key) {
			return InputManager::getInstance().IsKeyJustPressed(key);
				}, py::arg("key"),
					"True only on the frame the key was pressed")
			.def_static("is_key_released", [](int key) {
			return InputManager::getInstance().IsKeyReleased(key);
				}, py::arg("key"),
					"True only on the frame the key was released")

			.def_static("is_mouse_button_pressed", [](int button) {
			return InputManager::getInstance().IsMouseButtonPressed(button);
				}, py::arg("button"),
					"True every frame the mouse button is held down")
			.def_static("is_mouse_button_just_pressed", [](int button) {
			return InputManager::getInstance().IsMouseButtonJustPressed(button);
				}, py::arg("button"),
					"True only on the frame the mouse button was pressed")
			.def_static("is_mouse_button_released", [](int button) {
			return InputManager::getInstance().IsMouseButtonReleased(button);
				}, py::arg("button"),
					"True only on the frame the mouse button was released")

			.def_static("on_key_pressed", [](int key, py::function func) {
			return InputManager::getInstance().OnKeyPressed(key, [func]() {
				py::gil_scoped_acquire gil;
				try { func(); }
				catch (const py::error_already_set& e) {
					Console::AddMessage(Console::MessageType::Error,
						std::string("on_key_pressed callback error: ") + e.what());
				}
				});
				}, py::arg("key"), py::arg("callback"),
					"Fires every frame while the key is held. Returns an id usable with remove_key_pressed_callback().")

			.def_static("on_key_just_pressed", [](int key, py::function func) {
			return InputManager::getInstance().OnKeyJustPressed(key, [func]() {
				py::gil_scoped_acquire gil;
				try { func(); }
				catch (const py::error_already_set& e) {
					Console::AddMessage(Console::MessageType::Error,
						std::string("on_key_just_pressed callback error: ") + e.what());
				}
				});
				}, py::arg("key"), py::arg("callback"),
					"Fires once on the frame the key is pressed. Returns an id usable with "
					"remove_key_just_pressed_callback().")

			.def_static("on_key_released", [](int key, py::function func) {
			return InputManager::getInstance().OnKeyReleased(key, [func]() {
				py::gil_scoped_acquire gil;
				try { func(); }
				catch (const py::error_already_set& e) {
					Console::AddMessage(Console::MessageType::Error,
						std::string("on_key_released callback error: ") + e.what());
				}
				});
				}, py::arg("key"), py::arg("callback"),
					"Fires once on the frame the key is released. Returns an id usable with "
					"remove_key_released_callback().")

			.def_static("on_mouse_button_pressed", [](int button, py::function func) {
			return InputManager::getInstance().OnMouseButtonPressed(button, [func]() {
				py::gil_scoped_acquire gil;
				try { func(); }
				catch (const py::error_already_set& e) {
					Console::AddMessage(Console::MessageType::Error,
						std::string("on_mouse_button_pressed callback error: ") + e.what());
				}
				});
				}, py::arg("button"), py::arg("callback"),
					"Fires every frame while the mouse button is held. Returns an id usable with "
					"remove_mouse_button_pressed_callback().")

			.def_static("on_mouse_button_just_pressed", [](int button, py::function func) {
			return InputManager::getInstance().OnMouseButtonJustPressed(button, [func]() {
				py::gil_scoped_acquire gil;
				try { func(); }
				catch (const py::error_already_set& e) {
					Console::AddMessage(Console::MessageType::Error,
						std::string("on_mouse_button_just_pressed callback error: ") + e.what());
				}
				});
				}, py::arg("button"), py::arg("callback"),
					"Fires once on the frame the mouse button is pressed. Returns an id usable with "
					"remove_mouse_button_just_pressed_callback().")

			.def_static("on_mouse_button_released", [](int button, py::function func) {
			return InputManager::getInstance().OnMouseButtonReleased(button, [func]() {
				py::gil_scoped_acquire gil;
				try { func(); }
				catch (const py::error_already_set& e) {
					Console::AddMessage(Console::MessageType::Error,
						std::string("on_mouse_button_released callback error: ") + e.what());
				}
				});
				}, py::arg("button"), py::arg("callback"),
					"Fires once on the frame the mouse button is released. Returns an id usable with "
					"remove_mouse_button_released_callback().")

			.def_static("remove_key_pressed_callback", [](std::pair<int, int> id) {
			InputManager::getInstance().RemoveKeyPressedCallback(id);
				}, py::arg("id"),
					"Unregister a callback previously registered with on_key_pressed()")
			.def_static("remove_key_just_pressed_callback", [](std::pair<int, int> id) {
			InputManager::getInstance().RemoveKeyJustPressedCallback(id);
				}, py::arg("id"),
					"Unregister a callback previously registered with on_key_just_pressed()")
			.def_static("remove_key_released_callback", [](std::pair<int, int> id) {
			InputManager::getInstance().RemoveKeyReleasedCallback(id);
				}, py::arg("id"),
					"Unregister a callback previously registered with on_key_released()")
			.def_static("remove_mouse_button_pressed_callback", [](std::pair<int, int> id) {
			InputManager::getInstance().RemoveMouseButtonPressedCallback(id);
				}, py::arg("id"),
					"Unregister a callback previously registered with on_mouse_button_pressed()")
			.def_static("remove_mouse_button_just_pressed_callback", [](std::pair<int, int> id) {
			InputManager::getInstance().RemoveMouseButtonJustPressedCallback(id);
				}, py::arg("id"),
					"Unregister a callback previously registered with on_mouse_button_just_pressed()")
			.def_static("remove_mouse_button_released_callback", [](std::pair<int, int> id) {
			InputManager::getInstance().RemoveMouseButtonReleasedCallback(id);
				}, py::arg("id"),
					"Unregister a callback previously registered with on_mouse_button_released()");

		py::module_ keyMod = m.def_submodule("Key", "Common GLFW key codes. Attributes are plain ints, "
			"e.g. Key.SPACE, Key.A .. Key.Z, Key.NUM_0 .. Key.NUM_9, usable anywhere an int key code is expected.");
		keyMod.attr("SPACE") = static_cast<int>(GLFW_KEY_SPACE);
		keyMod.attr("ENTER") = static_cast<int>(GLFW_KEY_ENTER);
		keyMod.attr("ESCAPE") = static_cast<int>(GLFW_KEY_ESCAPE);
		keyMod.attr("LEFT_SHIFT") = static_cast<int>(GLFW_KEY_LEFT_SHIFT);
		keyMod.attr("LEFT_CONTROL") = static_cast<int>(GLFW_KEY_LEFT_CONTROL);
		keyMod.attr("LEFT_ALT") = static_cast<int>(GLFW_KEY_LEFT_ALT);
		keyMod.attr("UP") = static_cast<int>(GLFW_KEY_UP);
		keyMod.attr("DOWN") = static_cast<int>(GLFW_KEY_DOWN);
		keyMod.attr("LEFT") = static_cast<int>(GLFW_KEY_LEFT);
		keyMod.attr("RIGHT") = static_cast<int>(GLFW_KEY_RIGHT);
		for (char c = 'A'; c <= 'Z'; ++c) {
			keyMod.attr(std::string(1, c).c_str()) = static_cast<int>(GLFW_KEY_A + (c - 'A'));
		}
		for (char c = '0'; c <= '9'; ++c) {
			keyMod.attr((std::string("NUM_") + c).c_str()) = static_cast<int>(GLFW_KEY_0 + (c - '0'));
		}

		py::module_ mouseMod = m.def_submodule("Mouse", "Mouse button codes. Attributes are plain ints, "
			"e.g. Mouse.LEFT, Mouse.RIGHT, Mouse.MIDDLE, usable anywhere an int button code is expected.");
		mouseMod.attr("LEFT") = static_cast<int>(GLFW_MOUSE_BUTTON_LEFT);
		mouseMod.attr("RIGHT") = static_cast<int>(GLFW_MOUSE_BUTTON_RIGHT);
		mouseMod.attr("MIDDLE") = static_cast<int>(GLFW_MOUSE_BUTTON_MIDDLE);
	}

	std::unordered_map<PyObject*, std::function<py::object(Object*)>>& ComponentRegistry() {
		static std::unordered_map<PyObject*, std::function<py::object(Object*)>> registry;
		return registry;
	}

	std::unordered_map<PyObject*, std::function<void(Object*)>>& ComponentRemoverRegistry() {
		static std::unordered_map<PyObject*, std::function<void(Object*)>> registry;
		return registry;
	}

	std::unordered_map<PyObject*, std::function<py::object(Object&)>>& ComponentAdderRegistry() {
		static std::unordered_map<PyObject*, std::function<py::object(Object&)>> registry;
		return registry;
	}

	std::unordered_map<PyObject*, py::object>& RegisteredClassRefs() {
		static std::unordered_map<PyObject*, py::object> registry;
		return registry;
	}

	std::unordered_map<std::string, PyObject*>& VirtualPathToRegisteredKey() {
		static std::unordered_map<std::string, PyObject*> registry;
		return registry;
	}

	void RegisterScriptClassAsComponentType(const py::object& classObj, const std::string& virtualPath) {
		PyObject* key = classObj.ptr();

		auto pathIt = VirtualPathToRegisteredKey().find(virtualPath);
		if (pathIt != VirtualPathToRegisteredKey().end() && pathIt->second != key) {
			PyObject* staleKey = pathIt->second;
			ComponentRegistry().erase(staleKey);
			ComponentRemoverRegistry().erase(staleKey);
			ComponentAdderRegistry().erase(staleKey);
			RegisteredClassRefs().erase(staleKey);
		}
		VirtualPathToRegisteredKey()[virtualPath] = key;

		if (ComponentRegistry().count(key)) return;

		RegisteredClassRefs()[key] = classObj;

		ComponentRegistry()[key] = [key](Object* obj) -> py::object {
			py::gil_scoped_acquire gil;
			for (auto& comp : obj->components) {
				auto* script = dynamic_cast<ScriptComponent*>(comp.get());
				if (!script || !script->HasInstance()) continue;
				if (script->GetInstance().attr("__class__").ptr() == key) {
					return script->GetInstance();
				}
			}
			return py::none();
			};

		ComponentRemoverRegistry()[key] = [key](Object* obj) {
			py::gil_scoped_acquire gil;
			for (int i = 0; i < static_cast<int>(obj->components.size()); i++) {
				auto* script = dynamic_cast<ScriptComponent*>(obj->components[i].get());
				if (!script || !script->HasInstance()) continue;
				if (script->GetInstance().attr("__class__").ptr() == key) {
					obj->RemoveComponent(i);
					return;
				}
			}
			};

		ComponentAdderRegistry()[key] = [virtualPath](Object& obj) -> py::object {
			auto comp = std::make_unique<ScriptComponent>(&obj, virtualPath);
			ScriptComponent* raw = comp.get();
			obj.AddComponent(std::move(comp));

			raw->Activate();
			raw->EnsureLoaded();
			if (!raw->IsLoaded()) {
				throw py::value_error("add_component: failed to load script '" + virtualPath + "'");
			}
			return raw->GetInstance();
			};
	}

	bool TryAutoRegisterScriptClass(const py::object& componentClass) {
		py::gil_scoped_acquire gil;

		py::object fusionModule = py::module_::import("fusion");
		py::object scriptBaseClass = fusionModule.attr("Script");

		if (!PyType_Check(componentClass.ptr())) return false;
		if (componentClass.is(scriptBaseClass)) return false;

		int isSub = PyObject_IsSubclass(componentClass.ptr(), scriptBaseClass.ptr());
		if (isSub != 1) { if (isSub < 0) PyErr_Clear(); return false; }

		std::string absPathStr;
		try {
			py::object inspectModule = py::module_::import("inspect");
			absPathStr = inspectModule.attr("getfile")(componentClass).cast<std::string>();
		}
		catch (const py::error_already_set&) {
			PyErr_Clear();
			return false;
		}

		std::string virtualPath;
		if (absPathStr.rfind("res://", 0) == 0) {
			virtualPath = absPathStr;
		}
		else {
			virtualPath = FileManager::getInstance().AbsoluteToVirtual(absPathStr);
		}

		if (virtualPath.empty() || virtualPath == "res://") return false;

		RegisterScriptClassAsComponentType(componentClass, virtualPath);
		return true;
	}

	template <typename Registry>
	auto FindOrAutoRegister(Registry& registry, const py::object& componentClass) {
		auto it = registry.find(componentClass.ptr());
		if (it != registry.end()) {
			auto refIt = RegisteredClassRefs().find(componentClass.ptr());
			if (refIt == RegisteredClassRefs().end() || !refIt->second.is(componentClass)) {
				it = registry.end();
			}
		}
		if (it == registry.end() && TryAutoRegisterScriptClass(componentClass)) {
			it = registry.find(componentClass.ptr());
		}
		return it;
	}

	py::object GetComponentByPythonType(Object* parent, const py::object& componentClass) {
		if (!parent) return py::none();

		auto& registry = ComponentRegistry();
		auto it = FindOrAutoRegister(registry, componentClass);
		if (it == registry.end()) {
			throw py::type_error(
				"get_component: '" + py::str(componentClass).cast<std::string>() +
				"' is not a registered engine component type");
		}
		return it->second(parent);
	}

	void RemoveComponentFromObject(Object& obj, py::object componentClass) {
		auto& registry = ComponentRemoverRegistry();
		auto it = FindOrAutoRegister(registry, componentClass);
		if (it == registry.end()) {
			throw py::type_error(
				"remove_component: '" + py::str(componentClass).cast<std::string>() +
				"' is not a registered engine component type");
		}
		it->second(&obj);
	}

	bool HasComponentOnObject(Object* obj, const py::object& componentClass) {
		if (!obj) return false;

		auto& registry = ComponentRegistry();
		auto it = FindOrAutoRegister(registry, componentClass);
		if (it == registry.end()) {
			throw py::type_error(
				"has_component: '" + py::str(componentClass).cast<std::string>() +
				"' is not a registered engine component type");
		}
		return !it->second(obj).is_none();
	}

	py::object AddComponentToObject(Object& obj, py::object componentClass) {
		auto& registry = ComponentAdderRegistry();
		auto it = FindOrAutoRegister(registry, componentClass);
		if (it == registry.end()) {
			throw py::type_error(
				"add_component: '" + py::str(componentClass).cast<std::string>() +
				"' is not a registered engine component type");
		}

		if (HasComponentOnObject(&obj, componentClass)) {
			throw py::value_error(
				"add_component: Object '" + obj.name + "' already has a '" +
				py::str(componentClass).cast<std::string>() + "'");
		}

		return it->second(obj);
	}

	Object* AddObjectToScene(Object* obj, Object* parent) {
		if (!obj) {
			throw py::value_error("add_object: obj cannot be None");
		}
		if (obj->addedToScene) {
			throw py::value_error("add_object: object has already been added to the scene");
		}
		return ObjectManager::getInstance().AddExistingObject(std::unique_ptr<Object>(obj), parent);
	}

	void RemoveObjectFromScene(Object* obj) {
		if (!obj) {
			throw py::value_error("remove_object: obj cannot be None");
		}
		ObjectManager::getInstance().QueueRemoveObject(obj);
	}

	template <typename T, typename PyClass>
	void EnableGetComponent(PyClass& cls) {
		cls.def("get_component", [](T& self, py::object componentClass) {
			return GetComponentByPythonType(self.parent, componentClass);
			}, py::arg("component_class"),
				"Look up a component on this Object");
	}

	template <typename T, typename PyClass>
	void EnableAddComponent(PyClass& cls) {
		cls.def("add_component", [](T& self, py::object componentClass) {
			if (!self.parent) {
				throw py::value_error("add_component: component has no owning Object");
			}
			return AddComponentToObject(*self.parent, componentClass);
			}, py::arg("component_class"),
				"Attach a new component of the given type to this component's owning Object.\n\n"
				"Example:\n"
				"    ```python\n"
				"    render = self.add_component(RenderComponent)\n"
				"    ```");
	}

	template <typename T, typename PyClass>
	void EnableRemoveComponent(PyClass& cls) {
		cls.def("remove_component", [](T& self, py::object componentClass) {
			if (!self.parent) {
				throw py::value_error("remove_component: component has no owning Object");
			}
			RemoveComponentFromObject(*self.parent, componentClass);
			}, py::arg("component_class"),
				"Remove a component of the given type from this component's owning Object");
	}

	template <typename T, typename PyClass>
	void EnableHasComponent(PyClass& cls) {
		cls.def("has_component", [](T& self, py::object componentClass) {
			return HasComponentOnObject(self.parent, componentClass);
			}, py::arg("component_class"),
				"Check whether this component's owning Object has a component of the given type");
	}

	template <typename T, typename PyClass>
	void EnableGetOwner(PyClass& cls) {
		cls.def_property_readonly("owner", [](T& self) -> Object* {
			return self.parent;
			}, py::return_value_policy::reference,
			"The Object that owns this component")
			.def("get_owner", [](T& self) -> Object* {
			return self.parent;
				}, py::return_value_policy::reference,
				"The Object that owns this component");
	}

	template <typename T, typename PyClass>
	void EnableAddObject(PyClass& cls) {
		cls.def("add_object", [](T&, Object* obj, Object* parent) {
			return AddObjectToScene(obj, parent);
			}, py::arg("obj"), py::arg("parent") = nullptr,
				py::return_value_policy::reference,
				"Add a newly created Object to the scene, optionally parented to another Object");
	}

	template <typename T, typename PyClass>
	void EnableRemoveObject(PyClass& cls) {
		cls.def("remove_object", [](T&, Object* obj) {
			RemoveObjectFromScene(obj);
			}, py::arg("obj"),
				"Remove an object from the scene");
	}

	template <typename T, typename PyClass>
	void EnableAddChild(PyClass& cls) {
		cls.def("add_child", [](T& self, Object* obj) {
			if (!self.parent) {
				throw py::value_error("add_child: component has no owning Object");
			}
			return AddObjectToScene(obj, self.parent);
			}, py::arg("obj"),
				py::return_value_policy::reference,
				"Add obj as a child of this component's owning Object");
	}

	template <typename T>
	void RegisterComponentGetter(py::object pyClass) {
		RegisteredClassRefs()[pyClass.ptr()] = pyClass;

		ComponentRegistry()[pyClass.ptr()] = [](Object* obj) -> py::object {
			T* comp = obj->GetComponent<T>();
			if (!comp) return py::none();
			return py::cast(comp, py::return_value_policy::reference);
			};
	}

	template <typename T>
	void RegisterComponentRemover(py::object pyClass) {
		RegisteredClassRefs()[pyClass.ptr()] = pyClass;

		ComponentRemoverRegistry()[pyClass.ptr()] = [](Object* obj) {
			obj->RemoveComponent<T>();
			};
	}

	template <typename T>
	void RegisterComponentAdder(py::object pyClass, std::function<std::unique_ptr<T>(Object&)> factory) {
		RegisteredClassRefs()[pyClass.ptr()] = pyClass;

		ComponentAdderRegistry()[pyClass.ptr()] = [factory](Object& obj) -> py::object {
			auto comp = factory(obj);
			T* raw = comp.get();
			obj.RegisterComponentPointer(raw);
			obj.AddComponent(std::move(comp));
			raw->Activate();
			return py::cast(raw, py::return_value_policy::reference);
			};
	}

	void InjectAnonymousMarker(py::object& marker, const char* keyPrefix) {
		if (PyFrameObject* rawFrame = PyEval_GetFrame()) {
			py::object frame = py::reinterpret_borrow<py::object>(reinterpret_cast<PyObject*>(rawFrame));
			py::object locals = frame.attr("f_locals");
			py::object globals = frame.attr("f_globals");
			if (!locals.is(globals)) {
				static std::atomic<uint64_t> counter{ 0 };
				std::string key = std::string(keyPrefix) + std::to_string(counter++) + "__";
				locals[py::str(key)] = marker;
			}
		}
	}

	void RegisterScriptBindings(py::module_& m) {
		auto scriptClass = py::class_<ScriptBase, std::shared_ptr<ScriptBase>>(m, "Script")
			.def(py::init<>());

		EnableGetComponent<ScriptBase>(scriptClass);
		EnableGetOwner<ScriptBase>(scriptClass);
		EnableHasComponent<ScriptBase>(scriptClass);
		EnableAddComponent<ScriptBase>(scriptClass);
		EnableRemoveComponent<ScriptBase>(scriptClass);
		EnableAddObject<ScriptBase>(scriptClass);
		EnableAddChild<ScriptBase>(scriptClass);
		EnableRemoveObject<ScriptBase>(scriptClass);

		py::class_<ExportMarker>(m, "_ExportMarker");

		m.def("export", [](py::object value) {
			return ExportMarker{ value, ExportType::Default, "", "", 0.0f, 1.0f };
			}, py::arg("value"),
				"Mark a script attribute as editable in the inspector using the default "
				"widget for its type.\n\n"
				"Example:\n"
				"    ```python\n"
				"    name = export(\"Goblin\")\n"
				"    hp = export(100)\n"
				"    ```\n"
				"For customizable export, use the appropriate export function: export_range, export_color_picker");

		m.def("export_range", [](py::object value, float min, float max, bool slider, std::string prefix, std::string suffix) {
			if (!IsNumericOrVector(value)) {
				throw py::type_error("export_range: value must be an int, float, Vector2, "
					"Vector3, or Vector4, got " + PyTypeName(value));
			}
			ExportType type = slider ? ExportType::Slider : ExportType::Default;
			return ExportMarker{ value, type, prefix, suffix, min, max };
			}, py::arg("value"),
				py::arg("min") = -std::numeric_limits<float>::infinity(),
				py::arg("max") = std::numeric_limits<float>::infinity(),
				py::arg("slider") = false,
				py::arg("prefix") = "", py::arg("suffix") = "",
				"Mark a script attribute as editable within a min/max range. Shown as a "
				"bounded slider by default; pass slider=False for a plain input field that "
				"still applies min/max (and any prefix/suffix).\n\n"
				"Example:\n"
				"    ```python\n"
				"    speed = export_range(200.0, 0.0, 500.0)\n"
				"    hp = export_range(100, 0, 999, slider=False, suffix=\" hp\")\n"
				"    ```");

		m.def("export_drag", [](py::object value, float min, float max, std::string prefix, std::string suffix) {
			if (!IsNumericOrVector(value)) {
				throw py::type_error("export_drag: value must be an int, float, Vector2, "
					"Vector3, or Vector4, got " + PyTypeName(value));
			}
			return ExportMarker{ value, ExportType::Drag, prefix, suffix, min, max };
			}, py::arg("value"), py::arg("min") = 0.0f, py::arg("max") = 0.0f,
				py::arg("prefix") = "", py::arg("suffix") = "",
				"Mark a script attribute as editable with a click-and-drag field. "
				"min=max=0 (the default) means unbounded.\n\n"
				"Example:\n"
				"    ```python\n"
				"    jump_force = export_drag(15.0)\n"
				"    ammo = export_drag(30, 0, 999)\n"
				"    ```");

		m.def("export_angle_slider", [](py::object value, float minDegrees, float maxDegrees) {
			if (!py::isinstance<py::float_>(value)) {
				throw py::type_error("export_angle_slider: value must be a float (radians), "
					"got " + PyTypeName(value) + " — try a float literal like 0.0");
			}
			return ExportMarker{ value, ExportType::AngleSlider, "", "", minDegrees, maxDegrees };
			}, py::arg("value"), py::arg("min_degrees") = -360.0f, py::arg("max_degrees") = 360.0f,
				"Mark a float script attribute (stored in radians) as editable with an "
				"angle slider displayed in degrees.\n\n"
				"Example:\n"
				"    ```python\n"
				"    facing = export_angle_slider(0.0)\n"
				"    cone_angle = export_angle_slider(0.5, 0.0, 180.0)\n"
				"    ```");

		m.def("export_color_edit", [](py::object value) {
			if (!IsColorVector(value)) {
				throw py::type_error("export_color_edit: value must be a Vector3 or Vector4, "
					"got " + PyTypeName(value));
			}
			return ExportMarker{ value, ExportType::ColorEdit, "", "", 0.0f, 1.0f };
			}, py::arg("value"),
				"Mark a Vector3 or Vector4 script attribute as editable with a color "
				"swatch that opens a picker popup.\n\n"
				"Example:\n"
				"    ```python\n"
				"    tint = export_color_edit(Vector4(1, 1, 1, 1))\n"
				"    ```");

		m.def("export_color_picker", [](py::object value) {
			if (!IsColorVector(value)) {
				throw py::type_error("export_color_picker: value must be a Vector3 or Vector4, "
					"got " + PyTypeName(value));
			}
			return ExportMarker{ value, ExportType::ColorPicker, "", "", 0.0f, 1.0f };
			}, py::arg("value"),
				"Mark a Vector3 or Vector4 script attribute as editable with a full "
				"color picker always shown inline.\n\n"
				"Example:\n"
				"    ```python\n"
				"    glow_color = export_color_picker(Vector3(0.2, 0.8, 1.0))\n"
				"    ```");

		m.def("export_file", [](py::object value, std::string extension) {
			if (!py::isinstance<py::str>(value)) {
				throw py::type_error("export_file: value must be a str (a res:// path), got " + PyTypeName(value));
			}
			return ExportMarker{ value, ExportType::File, "", "", 0.0f, 1.0f, extension };
			}, py::arg("value"), py::arg("extension") = "*.*",
				"Mark a str script attribute as editable with a file picker that stores a "
				"res:// virtual path. Clicking opens a file dialog; files can also be "
				"dragged in from the resource browser. extension filters which files are "
				"shown/accepted, using ';'-separated glob patterns.\n\n"
				"Example:\n"
				"    ```python\n"
				"    icon = export_file(\"\", \"*.png;*.jpg;*.jpeg\")\n"
				"    ```");

		m.def("export_scene", [](py::object value) {
			if (!py::isinstance<py::str>(value)) {
				throw py::type_error("export_scene: value must be a str (a res:// path), got " + PyTypeName(value));
			}
			return ExportMarker{ value, ExportType::File, "", "", 0.0f, 1.0f, "*.fscene" };
			}, py::arg("value"),
				"Mark a str script attribute as editable with a file picker restricted to "
				".fscene files, storing a res:// virtual path.\n\n"
				"Example:\n"
				"    ```python\n"
				"    next_level = export_scene(\"res://levels/level_2.fscene\")\n"
				"    ```");

		m.def("export_image", [](py::object value) {
			if (!py::isinstance<py::str>(value)) {
				throw py::type_error("export_image: value must be a str (a res:// path), got " + PyTypeName(value));
			}
			return ExportMarker{ value, ExportType::Image, "", "", 0.0f, 1.0f, "*.png;*.jpg;*.jpeg" };
			}, py::arg("value"),
				"Mark a str script attribute as editable with an image picker that stores a "
				"res:// virtual path. Shows a thumbnail preview and accepts .png/.jpg/.jpeg, "
				"by browsing or dragging from the resource browser.\n\n"
				"Example:\n"
				"    ```python\n"
				"    sprite = export_image(\"res://textures/hero.png\")\n"
				"    ```");
		m.def("export_audio", [](py::object value) {
			if (!py::isinstance<py::str>(value)) {
				throw py::type_error("export_audio: value must be a str (a res:// path), got " + PyTypeName(value));
			}
			return ExportMarker{ value, ExportType::Audio, "", "", 0.0f, 1.0f, "*.wav;*.mp3" };
			}, py::arg("value"),
				"Mark a str script attribute as editable with an audio picker that stores a "
				"res:// virtual path. Shows a player with a waveform and accepts .wav/.mp3.\n\n"
				"Example:\n"
				"    ```python\n"
				"    jump_sound = export_audio(\"res://sfx/jump.mp3\")\n"
				"    ```");
		m.def("export_folder", [](py::object value) {
			if (!py::isinstance<py::str>(value)) {
				throw py::type_error("export_folder: value must be a str (a res:// path), got " + PyTypeName(value));
			}
			return ExportMarker{ value, ExportType::Folder, "", "", 0.0f, 1.0f };
			}, py::arg("value"),
				"Mark a str script attribute as editable with a folder picker that stores a "
				"res:// virtual path. Folders can be chosen by browsing or by dragging from "
				"the resource browser.\n\n"
				"Example:\n"
				"    ```python\n"
				"    level_dir = export_folder(\"res://levels\")\n"
				"    ```");
		m.def("export_object", [](py::object value, py::object blockingFunc) {
			const bool isObjectInstance = py::isinstance<Object>(value);
			const bool isObjectClass = PyType_Check(value.ptr()) && value.is(py::type::of<Object>());
			if (!isObjectInstance && !isObjectClass) {
				throw py::type_error("export_object: value must be the Object class or an Object instance, got "
					+ PyTypeName(value));
			}
			if (!blockingFunc.is_none() && !PyCallable_Check(blockingFunc.ptr())) {
				throw py::type_error("export_object: blocking_func must be callable or None, got "
					+ PyTypeName(blockingFunc));
			}
			ExportMarker marker{ value, ExportType::Default, "", "", 0.0f, 1.0f, "" };
			marker.blockFunc = blockingFunc;
			return marker;
			}, py::arg("value"), py::arg("blocking_func") = py::none(),
				"Mark an Object script attribute as editable with the object picker, optionally "
				"preventing some Objects from being selected.\n\n"
				"blocking_func is called with each candidate Object while the picker is open. Return "
				"None (or '' / False) to allow the Object, or a str explaining why it can't be "
				"selected (returning True blocks it with a generic message). Blocked Objects are "
				"greyed out in the picker and show the reason as a tooltip. The check only applies to "
				"the editor picker; it does not stop scripts from assigning the attribute directly. "
				"Keep it cheap: it runs for every visible Object each frame the picker is open.\n\n"
				"Example:\n"
				"    ```python\n"
				"    def no_rigidbody(obj):\n"
				"        if obj.has_component(RigidBodyComponent):\n"
				"            return \"This object has a RigidBodyComponent\"\n"
				"        return None\n\n"
				"    target = export_object(Object, no_rigidbody)\n"
				"    other = export_object(Object, lambda o: \"Hidden\" if o.hidden else None)\n"
				"    ```\n"
				"Plain export(Object) still works and has no restrictions.");
		m.def("export_section", [](std::string name) {
			if (name.empty()) {
				throw py::value_error("export_section: section name cannot be empty");
			}

			py::object marker = py::cast(ExportMarker{ py::str(name), ExportType::Section, "", "", 0.0f, 1.0f });
			InjectAnonymousMarker(marker, "__fusion_anon_section_");
			return marker;
			}, py::arg("name"),
				"Create a collapsible inspector section. All exported properties "
				"following this marker are displayed inside the section until another "
				"section marker is encountered. Can be used as a bare statement.\n\n"
				"Example:\n"
				"    ```python\n"
				"    export_section(\"Visuals\")\n"
				"    color = export_color_edit(Vector4(1, 1, 1, 1))\n"
				"    ```");
		m.def("export_sub_section", [](std::string name) {
			if (name.empty()) {
				throw py::value_error("export_sub_section: sub-section name cannot be empty");
			}

			py::object marker = py::cast(ExportMarker{ py::str(name), ExportType::SubSection, "", "", 0.0f, 1.0f });
			InjectAnonymousMarker(marker, "__fusion_anon_subsection_");
			return marker;
			}, py::arg("name"),
				"Create a collapsible inspector sub-section, nested inside whichever "
				"export_section is currently open (or at the top level if none is). "
				"Properties following this marker are displayed inside it until another "
				"section or sub-section marker is encountered. Can be used as a bare "
				"statement.\n\n"
				"Example:\n"
				"    ```python\n"
				"    export_section(\"Movement\")\n"
				"    speed = export(5.0)\n"
				"    export_sub_section(\"Advanced\")\n"
				"    acceleration_curve = export(1.0)\n"
				"    ```");

		m.def("get_script", &ImportScriptClass, py::arg("path"),
			"Import and return the Script subclass at the given res:// path. Only needed "
			"for genuinely dynamic/data-driven loading — for normal use, just import the "
			"class directly, e.g. `from scripts.enemy import Enemy`.");
	}

	void RegisterConsoleBindings(py::module_& m) {
		py::class_<Console>(m, "Console",
			"Prints messages to the in-editor console. All methods are static — call "
			"them directly on the class, e.g. Console.Print(\"hello\").")
			.def_static("Print", [](const py::object& obj) {
			Console::AddMessage(Console::MessageType::Info, py::str(obj).cast<std::string>());
				}, py::arg("value"),
					"Log an informational message to the console. value is converted with str().")
			.def_static("PrintWarning", [](const py::object& obj) {
			Console::AddMessage(Console::MessageType::Warning, py::str(obj).cast<std::string>());
				}, py::arg("value"),
					"Log a warning message to the console. value is converted with str().")
			.def_static("PrintError", [](const py::object& obj) {
			Console::AddMessage(Console::MessageType::Error, py::str(obj).cast<std::string>());
				}, py::arg("value"),
					"Log an error message to the console. value is converted with str().");
	}

	void RegisterShapeBindings(py::module_& m) {
		py::class_<PolygonShape>(m, "PolygonShape")
			.def(py::init<>())
			.def(py::init([](std::vector<glm::vec3> points) {
			PolygonShape s;

			if (points.size() < 3) {
				throw py::value_error("PolygonShape requires at least 3 points");
			}

			float minX = points[0].x, maxX = points[0].x;
			float minY = points[0].y, maxY = points[0].y;
			for (auto& p : points) {
				minX = std::min(minX, p.x); maxX = std::max(maxX, p.x);
				minY = std::min(minY, p.y); maxY = std::max(maxY, p.y);
			}
			float rangeX = (maxX - minX) > 1e-6f ? (maxX - minX) : 1.0f;
			float rangeY = (maxY - minY) > 1e-6f ? (maxY - minY) : 1.0f;

			s.vertices.reserve(points.size() * 5);
			for (auto& p : points) {
				float u = (p.x - minX) / rangeX;
				float v = (p.y - minY) / rangeY;
				s.vertices.insert(s.vertices.end(), { p.x, p.y, p.z, u, v });
			}

			return s;
				}), py::arg("points"),
					"Build a polygon from a list of Vector3 points in local coordinates.\n\n"
					"Example:\n"
					"    ```python\n"
					"    PolygonShape([Vector3(0,0,0), Vector3(1,0,0), Vector3(0,1,0)])\n"
					"    ```")
			.def_readwrite("vertices", &PolygonShape::vertices,
				"Flattened vertex buffer: 5 floats per vertex (x, y, z, u, v), in the order "
				"the points were given to the constructor. Read/write, but prefer "
				"constructing a new PolygonShape over editing this in place.");

		py::class_<RectangleShape>(m, "RectangleShape")
			.def(py::init<>())
			.def(py::init([](glm::vec3 center, float width, float height) {
			RectangleShape s;
			s.center = center;
			s.width = width;
			s.height = height;
			return s;
				}), py::arg("center"), py::arg("width"), py::arg("height"))
			.def_readwrite("center", &RectangleShape::center,
				"Local-space center of the rectangle")
			.def_readwrite("width", &RectangleShape::width,
				"Width of the rectangle in local units")
			.def_readwrite("height", &RectangleShape::height,
				"Height of the rectangle in local units");

		py::class_<CircleShape>(m, "CircleShape")
			.def(py::init<>())
			.def(py::init([](glm::vec3 center, float radius, int segments, int physicsSegments) {
			CircleShape s;
			s.center = center;
			s.radius = radius;
			s.segments = segments;
			return s;
				}), py::arg("center"), py::arg("radius"),
					py::arg("segments") = 30, py::arg("physics_segments") = 30)
			.def_readwrite("center", &CircleShape::center,
				"Local-space center of the circle")
			.def_readwrite("radius", &CircleShape::radius,
				"Radius of the circle in local units")
			.def_readwrite("segments", &CircleShape::segments,
				"Number of segments used to render the circle's outline");
	}

	void RegisterPhysicsBindings(py::module_& m) {
		py::enum_<CollisionLayer>(m, "CollisionLayer",
			"Collision layer bit flags. Combine multiple with |, e.g. "
			"CollisionLayer.LAYER_1 | CollisionLayer.LAYER_3")
			.value("LAYER_1", CollisionLayer::LAYER_1)
			.value("LAYER_2", CollisionLayer::LAYER_2)
			.value("LAYER_3", CollisionLayer::LAYER_3)
			.value("LAYER_4", CollisionLayer::LAYER_4)
			.value("LAYER_5", CollisionLayer::LAYER_5)
			.value("LAYER_6", CollisionLayer::LAYER_6)
			.value("LAYER_7", CollisionLayer::LAYER_7)
			.value("LAYER_8", CollisionLayer::LAYER_8)
			.value("LAYER_9", CollisionLayer::LAYER_9)
			.value("LAYER_10", CollisionLayer::LAYER_10)
			.value("LAYER_11", CollisionLayer::LAYER_11)
			.value("LAYER_12", CollisionLayer::LAYER_12)
			.value("LAYER_13", CollisionLayer::LAYER_13)
			.value("LAYER_14", CollisionLayer::LAYER_14)
			.value("LAYER_15", CollisionLayer::LAYER_15)
			.value("LAYER_16", CollisionLayer::LAYER_16)
			.def(py::self | py::self)
			.def(py::self & py::self)
			.def(py::self ^ py::self)
			.def(~py::self);

		py::enum_<CollisionMask>(m, "CollisionMask",
			"Collision mask bit flags. Combine multiple with |, e.g. "
			"CollisionMask.LAYER_1 | CollisionMask.LAYER_3")
			.value("LAYER_1", CollisionMask::LAYER_1)
			.value("LAYER_2", CollisionMask::LAYER_2)
			.value("LAYER_3", CollisionMask::LAYER_3)
			.value("LAYER_4", CollisionMask::LAYER_4)
			.value("LAYER_5", CollisionMask::LAYER_5)
			.value("LAYER_6", CollisionMask::LAYER_6)
			.value("LAYER_7", CollisionMask::LAYER_7)
			.value("LAYER_8", CollisionMask::LAYER_8)
			.value("LAYER_9", CollisionMask::LAYER_9)
			.value("LAYER_10", CollisionMask::LAYER_10)
			.value("LAYER_11", CollisionMask::LAYER_11)
			.value("LAYER_12", CollisionMask::LAYER_12)
			.value("LAYER_13", CollisionMask::LAYER_13)
			.value("LAYER_14", CollisionMask::LAYER_14)
			.value("LAYER_15", CollisionMask::LAYER_15)
			.value("LAYER_16", CollisionMask::LAYER_16)
			.def(py::self | py::self)
			.def(py::self & py::self)
			.def(py::self ^ py::self)
			.def(~py::self);

		m.def("layer_overlap", [](uint16_t layerA, uint16_t maskA, uint16_t layerB, uint16_t maskB) {
			return layerOverlap(layerA, maskA, layerB, maskB);
			}, py::arg("layer_a"), py::arg("mask_a"), py::arg("layer_b"), py::arg("mask_b"),
				"Check whether an (layer, mask) pair on object A would collide with (layer, mask) on object B");

		py::enum_<CollisionType>(m, "CollisionType",
			"The kind of bodies involved in a collision, as reported on CollisionEventData.type")
			.value("RigidVsRigid", CollisionType::RigidVsRigid)
			.value("RigidVsStatic", CollisionType::RigidVsStatic)
			.value("StaticVsStatic", CollisionType::StaticVsStatic)
			.value("RigidVsSoft", CollisionType::RigidVsSoft)
			.value("SoftVsSoft", CollisionType::SoftVsSoft)
			.value("FluidVsRigid", CollisionType::FluidVsRigid)
			.value("FluidVsSoft", CollisionType::FluidVsSoft)
			.value("GasVsRigid", CollisionType::GasVsRigid)
			.value("GasVsSoft", CollisionType::GasVsSoft)
			.export_values();

		py::class_<CollisionEventData>(m, "CollisionEventData",
			"Snapshot of a single collision, passed to callbacks registered via "
			"CollisionComponent.add_collision_callback() and friends.")
			.def_readonly("type", &CollisionEventData::type,
				"The CollisionType (RigidVsRigid, RigidVsSoft, etc.) of this collision")
			.def_property_readonly("self", [](CollisionEventData& self) -> Object* { return self.self; },
				py::return_value_policy::reference,
				"The Object whose CollisionComponent this callback is registered on")
			.def_property_readonly("other", [](CollisionEventData& self) -> Object* { return self.other; },
				py::return_value_policy::reference,
				"The other Object involved in the collision")
			.def_readonly("shape_id", &CollisionEventData::selfShapeId,
				"Id of the colliding shape on self, as returned by CollisionComponent.add_shape()")
			.def_readonly("other_shape_id", &CollisionEventData::otherShapeId,
				"Id of the colliding shape on other")
			.def_readonly("point", &CollisionEventData::point,
				"World-space contact point")
			.def_readonly("normal", &CollisionEventData::normal,
				"World-space contact normal, pointing away from self")
			.def_readonly("penetration", &CollisionEventData::penetration,
				"Overlap depth along the contact normal, in world units")
			.def("__repr__", [](const CollisionEventData& d) {
			std::ostringstream ss;
			ss << "CollisionEventData(shape_id=" << d.selfShapeId
				<< ", other_shape_id=" << d.otherShapeId
				<< ", penetration=" << d.penetration << ")";
			return ss.str();
				});

		py::class_<RayCastHit>(m, "RayCastHit",
			"Result of a Physics.raycast() query. Falsy (bool(hit) is False) when nothing was hit.")
			.def(py::init<>())
			.def_readonly("hit", &RayCastHit::hit,
				"Whether the ray hit anything")
			.def_property_readonly("object", [](RayCastHit& self) -> Object* { return self.object; },
				py::return_value_policy::reference,
				"The Object that was hit, or None if hit is False")
			.def_readonly("point", &RayCastHit::point,
				"World-space point where the ray hit")
			.def_readonly("normal", &RayCastHit::normal,
				"World-space surface normal at the hit point")
			.def_readonly("distance", &RayCastHit::distance,
				"Distance from the ray's origin to the hit point")
			.def_readonly("edge_index", &RayCastHit::edgeIndex,
				"Index of the shape edge that was hit")
			.def_readonly("is_soft_body", &RayCastHit::isSoftBody,
				"Whether the hit object was a soft body")
			.def("__bool__", [](const RayCastHit& h) { return h.hit; },
				"Allows 'if hit:' instead of 'if hit.hit:'")
			.def("__repr__", [](const RayCastHit& h) {
			if (!h.hit) return std::string("RayCastHit(hit=False)");
			std::ostringstream ss;
			ss << "RayCastHit(hit=True, distance=" << h.distance << ")";
			return ss.str();
				});

		py::module_ physicsMod = m.def_submodule("Physics", "Physics engine queries");

		physicsMod.def("raycast", [](glm::vec3 origin, glm::vec3 direction, float length,
			std::optional<uint16_t> collisionLayer, std::vector<Object*> ignoreObjects) {
				return PhysicsEngine::getInstance().RayCast(origin, direction, length, collisionLayer, ignoreObjects);
			},
			py::arg("origin"), py::arg("direction"), py::arg("length"),
			py::arg("collision_layer") = py::none(), py::arg("ignore_objects") = std::vector<Object*>{},
			"Cast a ray and return the closest hit. collision_layer=None hits every layer.\n\n"
			"Example:\n"
			"    ```python\n"
			"    hit = Physics.raycast(pos, Vector3(0,-1,0), 5.0, CollisionMask.LAYER_1, [self.owner])\n"
			"    ```");

		physicsMod.def("raycast_all", [](glm::vec3 origin, glm::vec3 direction, float length,
			std::optional<uint16_t> collisionLayer, std::vector<Object*> ignoreObjects) {
				return PhysicsEngine::getInstance().RayCastAll(origin, direction, length, collisionLayer, ignoreObjects);
			},
			py::arg("origin"), py::arg("direction"), py::arg("length"),
			py::arg("collision_layer") = py::none(), py::arg("ignore_objects") = std::vector<Object*>{},
			"Cast a ray and return every hit, sorted nearest-first.");
	}

	void RegisterFileBindings(py::module_& m) {
		py::module_ fileMod = m.def_submodule("File", "File management");

		fileMod.def("virtual_to_absolute", [](const std::string& virtualPath) {
			return FileManager::getInstance().VirtualToAbsolute(virtualPath).string();
			}, py::arg("virtual_path"),
				"Resolve a res:// virtual path (as stored by export_file/export_scene) to a "
				"real filesystem path.\n\n"
				"Example:\n"
				"    ```python\n"
				"    abs_path = File.virtual_to_absolute(self.model_path)\n"
				"    ```");

		fileMod.def("absolute_to_virtual", [](const std::string& absolutePath) {
			return FileManager::getInstance().AbsoluteToVirtual(absolutePath);
			}, py::arg("absolute_path"),
				"Convert a real filesystem path back into a res:// virtual path.\n\n"
				"Example:\n"
				"    ```python\n"
				"    virtual_path = File.absolute_to_virtual(abs_path)\n"
				"    ```");
	}

	void RegisterRendererBindings(py::module_& m) {
		py::module_ renderMod = m.def_submodule("Render", "Immediate-mode debug drawing");

		renderMod.def("draw_line", [](glm::vec3 p1, glm::vec3 p2, glm::vec4 color, float thickness, bool screenSpace) {
			Renderer::getInstance().DrawLine(p1, p2, color, thickness, screenSpace);
			}, py::arg("p1"), py::arg("p2"), py::arg("color"), py::arg("thickness") = 1.0f, py::arg("screen_space") = false,
				"Draw a line between two world-space points for one frame.\n\n"
				"Example:\n"
				"    ```python\n"
				"    Render.draw_line(Vector3(0,0,0), Vector3(1,1,0), Vector4(1,0,0,1))\n"
				"    ```");

		renderMod.def("draw_arrow", [](glm::vec3 origin, glm::vec3 direction, float length, glm::vec4 color,
			float thickness, float headLength, float headAngleDeg, bool screenSpace) {
				Renderer::getInstance().DrawArrow(origin, direction, length, color, thickness, headLength, headAngleDeg, screenSpace);
			}, py::arg("origin"), py::arg("direction"), py::arg("length"), py::arg("color"),
				py::arg("thickness") = 1.0f, py::arg("head_length") = 0.15f, py::arg("head_angle_deg") = 25.0f,
				py::arg("screen_space") = false,
				"Draw an arrow from origin along direction (auto-normalized) for one frame.\n\n"
				"Example:\n"
				"    ```python\n"
				"    Render.draw_arrow(pos, Vector3(0,1,0), 1.5, Vector4(0,1,0,1))\n"
				"    ```");

		renderMod.def("draw_circle", [](glm::vec3 center, float radius, glm::vec4 color, int segments,
			float thickness, bool screenSpace) {
				Renderer::getInstance().DrawCircle(center, radius, color, segments, thickness, screenSpace);
			}, py::arg("center"), py::arg("radius"), py::arg("color"), py::arg("segments") = 32,
				py::arg("thickness") = 1.0f, py::arg("screen_space") = false,
				"Draw a circle outline for one frame.\n\n"
				"Example:\n"
				"    ```python\n"
				"    Render.draw_circle(pos, 1.0, Vector4(1,1,0,1))\n"
				"    ```");

		renderMod.def("draw_filled_polygon", [](std::vector<glm::vec3> worldPoints, glm::vec4 fillColor,
			glm::vec4 outlineColor, float outlineThickness) {
				Renderer::getInstance().DrawFilledPolygon(worldPoints, fillColor, outlineColor, outlineThickness);
			}, py::arg("world_points"), py::arg("fill_color"), py::arg("outline_color"), py::arg("outline_thickness") = 1.0f,
				"Draw a filled, outlined polygon from world-space points (min 3) for one frame.\n\n"
				"Example:\n"
				"    ```python\n"
				"    Render.draw_filled_polygon(\n"
				"        [Vector3(0,0,0), Vector3(1,0,0), Vector3(0,1,0)],\n"
				"        Vector4(1,0,0,0.5), Vector4(1,0,0,1))\n"
				"    ```");
	}

	void RegisterConstraintBindings(py::module_& m) {
		auto constraintClass = py::class_<Constraint, std::shared_ptr<Constraint>>(m, "Constraint",
			"Base class for physics constraints (DistanceConstraint, SpringConstraint, "
			"RevoluteConstraint, WeldConstraint, PrismaticConstraint). Not constructed directly.")
			.def_property_readonly("name", [](Constraint& self) { return self.Name; },
				"The constraint's type name, e.g. 'DistanceConstraint'")

			.def_property("beta",
				[](Constraint& self) { return self.beta; },
				[](Constraint& self, float b) { self.beta = b; },
				"Baumgarte position-correction factor (0-1). Higher values correct "
				"constraint drift faster but can introduce jitter.")
			.def("set_beta", [](Constraint& self, float b) { self.beta = b; }, py::arg("beta"),
				"Set beta. See the beta property.")

			.def_property("draw_constraint",
				[](Constraint& self) { return self.canDrawConstraint; },
				[](Constraint& self, bool draw) { self.canDrawConstraint = draw; },
				"Whether to draw this constraint's debug visualization in the editor/game view")
			.def("set_draw_constraint", [](Constraint& self, bool draw) { self.canDrawConstraint = draw; },
				py::arg("draw_constraint"),
				"Set draw_constraint. See the draw_constraint property.")

			.def_property_readonly("object_a", [](Constraint& self) -> Object* { return self.objectA.obj; },
				py::return_value_policy::reference,
				"The first Object this constraint is attached to")
			.def_property_readonly("object_b", [](Constraint& self) -> Object* { return self.objectB.obj; },
				py::return_value_policy::reference,
				"The second Object this constraint is attached to, or None")

			.def("set_object_a", [](Constraint& self, Object* obj) {
			self.SetObjectA(PhysicsEngine::getInstance().GetBodyFromObject(obj));
				}, py::arg("object"),
					"Change the owning object (Object A). Attach point resets to that object's center.")
			.def("set_object_b", [](Constraint& self, Object* obj) {
			self.SetObjectB(PhysicsEngine::getInstance().GetBodyFromObject(obj));
				}, py::arg("object"),
					"Change the other object (Object B), or None to detach it. Attach point resets "
					"to that object's center.")

			.def_property("use_center_a",
				[](Constraint& self) { return self.UseCenterA(); },
				[](Constraint& self, bool useCenter) {
					self.useCenterA = useCenter;
					if (useCenter && self.objectA.obj) {
						if (RenderComponent* rc = self.objectA.obj->GetComponent<RenderComponent>())
							self.attachPointA = rc->GetCenter();
					}
				},
				"Whether Object A's attach point tracks its RenderComponent center automatically. "
				"Setting this to True immediately snaps attach_point_a to that center; setting "
				"attach_point_a directly turns this back off.")
			.def_property("use_center_b",
				[](Constraint& self) { return self.UseCenterB(); },
				[](Constraint& self, bool useCenter) {
					self.useCenterB = useCenter;
					if (useCenter && self.objectB.obj) {
						if (RenderComponent* rc = self.objectB.obj->GetComponent<RenderComponent>())
							self.attachPointB = rc->GetCenter();
					}
				},
				"Whether Object B's attach point tracks its RenderComponent center automatically. "
				"Setting this to True immediately snaps attach_point_b to that center; setting "
				"attach_point_b directly turns this back off.")

			.def_property("attach_point_a",
				[](Constraint& self) { return self.attachPointA; },
				[](Constraint& self, glm::vec3 p) { self.attachPointA = p; self.useCenterA = false; },
				"Local-space attach point on Object A. Setting this disables use_center_a.")
			.def_property("attach_point_b",
				[](Constraint& self) { return self.attachPointB; },
				[](Constraint& self, glm::vec3 p) { self.attachPointB = p; self.useCenterB = false; },
				"Local-space attach point on Object B. Setting this disables use_center_b.")

			.def("get_attach_world_a", &Constraint::GetAttachWorldA,
				"World-space position of attach_point_a, given Object A's current transform")
			.def("get_attach_world_b", &Constraint::GetAttachWorldB,
				"World-space position of attach_point_b, given Object B's current transform")

			.def("__repr__", [](Constraint& self) {
			std::ostringstream ss;
			ss << self.Name << "(object_a=" << (self.objectA.obj ? self.objectA.obj->name : "None")
				<< ", object_b=" << (self.objectB.obj ? self.objectB.obj->name : "None") << ")";
			return ss.str();
				});

		py::class_<DistanceConstraint, Constraint, std::shared_ptr<DistanceConstraint>>(m, "DistanceConstraint")
			.def(py::init([](Object* objectA, Object* objectB, float distance, bool extendable, bool retractable) {
			if (!objectA) {
				throw py::value_error("DistanceConstraint: object_a cannot be None");
			}

			RenderComponent* rcA = objectA->GetComponent<RenderComponent>();
			if (!rcA) {
				throw py::value_error("DistanceConstraint: object_a has no RenderComponent");
			}

			PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
			PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

			glm::vec3 attachA = rcA->GetCenter();
			glm::vec3 attachB(0.0f);
			if (objectB) {
				if (RenderComponent* rcB = objectB->GetComponent<RenderComponent>())
					attachB = rcB->GetCenter();
				else if (EditorRenderComponent* ercB = objectB->GetComponent<EditorRenderComponent>())
					attachB = ercB->GetCenter();
			}

			return std::make_shared<DistanceConstraint>(bodyA, bodyB, attachA, attachB,
				distance, extendable, retractable);
				}), py::arg("object_a"), py::arg("object_b") = nullptr, py::arg("distance"),
					py::arg("extendable") = false, py::arg("retractable") = false,
					"Create a distance constraint attached at object_a's and object_b's centers "
					"by default. Not part of the scene until passed to "
					"ConstraintComponent.add_constraint().\n\n"
					"Example:\n"
					"    ```python\n"
					"    dc = DistanceConstraint(self.owner, target, 5.0)\n"
					"    cc = self.add_component(ConstraintComponent)\n"
					"    cc.add_constraint(dc)\n"
					"    ```")

			.def(py::init([](Object* objectA, Object* objectB, glm::vec3 attachPointA, glm::vec3 attachPointB,
				float distance, bool extendable, bool retractable) {
					if (!objectA) {
						throw py::value_error("DistanceConstraint: object_a cannot be None");
					}

					PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
					PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

					return std::make_shared<DistanceConstraint>(bodyA, bodyB, attachPointA, attachPointB,
						distance, extendable, retractable);
				}), py::arg("object_a"), py::arg("object_b"), py::arg("attach_point_a"), py::arg("attach_point_b"),
					py::arg("distance"), py::arg("extendable") = false, py::arg("retractable") = false,
					"Create a distance constraint at explicit local-space attach points on each object "
					"(pass Vector3(0,0,0) for object_b's attach point if object_b is None).\n\n"
					"Example:\n"
					"    ```python\n"
					"    dc = DistanceConstraint(self.owner, target, Vector3(0.5, 0, 0), Vector3(0, 0, 0), 5.0)\n"
					"    cc = self.add_component(ConstraintComponent)\n"
					"    cc.add_constraint(dc)\n"
					"    ```")

			.def_property("distance",
				[](DistanceConstraint& self) { return self.distance; },
				[](DistanceConstraint& self, float d) { self.distance = d; },
				"Target distance the constraint tries to maintain between its two attach points")
			.def("set_distance", [](DistanceConstraint& self, float d) { self.distance = d; }, py::arg("distance"),
				"Set distance. See the distance property.")

			.def_property("extendable",
				[](DistanceConstraint& self) { return self.extendable; },
				[](DistanceConstraint& self, bool e) { self.extendable = e; },
				"If True, the two bodies may move further apart than distance (rope-like); "
				"the constraint only resists moving closer")
			.def("set_extendable", [](DistanceConstraint& self, bool e) { self.extendable = e; }, py::arg("extendable"),
				"Set extendable. See the extendable property.")

			.def_property("retractable",
				[](DistanceConstraint& self) { return self.retractable; },
				[](DistanceConstraint& self, bool r) { self.retractable = r; },
				"If True, the two bodies may move closer than distance (rod pushing only); "
				"the constraint only resists moving further apart")
			.def("set_retractable", [](DistanceConstraint& self, bool r) { self.retractable = r; }, py::arg("retractable"),
				"Set retractable. See the retractable property.");

		py::class_<SpringConstraint, Constraint, std::shared_ptr<SpringConstraint>>(m, "SpringConstraint")
			.def(py::init([](Object* objectA, Object* objectB, float length, float stiffness, float damping) {
			if (!objectA) {
				throw py::value_error("SpringConstraint: object_a cannot be None");
			}
			RenderComponent* rcA = objectA->GetComponent<RenderComponent>();
			if (!rcA) {
				throw py::value_error("SpringConstraint: object_a has no RenderComponent");
			}

			PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
			PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

			glm::vec3 attachA = rcA->GetCenter();
			glm::vec3 attachB(0.0f);
			if (objectB) {
				if (RenderComponent* rcB = objectB->GetComponent<RenderComponent>())
					attachB = rcB->GetCenter();
				else if (EditorRenderComponent* ercB = objectB->GetComponent<EditorRenderComponent>())
					attachB = ercB->GetCenter();
			}

			return std::make_shared<SpringConstraint>(bodyA, bodyB, attachA, attachB, length, stiffness, damping);
				}), py::arg("object_a"), py::arg("object_b") = nullptr, py::arg("length"),
					py::arg("stiffness") = 15.0f, py::arg("damping") = 7.0f,
					"Create a spring constraint attached at object_a's and object_b's centers "
					"by default.\n\n"
					"Example:\n"
					"    ```python\n"
					"    sc = SpringConstraint(self.owner, target, 5.0)\n"
					"    cc.add_constraint(sc)\n"
					"    ```")

			.def(py::init([](Object* objectA, Object* objectB, glm::vec3 attachPointA, glm::vec3 attachPointB,
				float length, float stiffness, float damping) {
					if (!objectA) {
						throw py::value_error("SpringConstraint: object_a cannot be None");
					}
					PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
					PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

					auto constraint = std::make_shared<SpringConstraint>(bodyA, bodyB, attachPointA, attachPointB,
						length, stiffness, damping);
					constraint->useCenterA = false;
					constraint->useCenterB = false;
					return constraint;
				}), py::arg("object_a"), py::arg("object_b"), py::arg("attach_point_a"), py::arg("attach_point_b"),
					py::arg("length"), py::arg("stiffness") = 15.0f, py::arg("damping") = 7.0f,
					"Create a spring constraint at explicit local-space attach points on each object.")

			.def_property("length",
				[](SpringConstraint& self) { return self.length; },
				[](SpringConstraint& self, float l) { self.length = l; },
				"Rest length of the spring")
			.def("set_length", [](SpringConstraint& self, float l) { self.length = l; }, py::arg("length"),
				"Set length. See the length property.")

			.def_property("stiffness",
				[](SpringConstraint& self) { return self.stiffness; },
				[](SpringConstraint& self, float s) { self.stiffness = s; },
				"Spring constant. Higher values pull back to the rest length more strongly.")
			.def("set_stiffness", [](SpringConstraint& self, float s) { self.stiffness = s; }, py::arg("stiffness"),
				"Set stiffness. See the stiffness property.")

			.def_property("damping",
				[](SpringConstraint& self) { return self.damping; },
				[](SpringConstraint& self, float d) { self.damping = d; },
				"Damping coefficient. Higher values reduce oscillation around the rest length.")
			.def("set_damping", [](SpringConstraint& self, float d) { self.damping = d; }, py::arg("damping"),
				"Set damping. See the damping property.");

		py::enum_<MotorMode>(m, "MotorMode",
			"Drive mode of a RevoluteConstraint's motor")
			.value("Off", MotorMode::Off, "No motor; the joint rotates freely (subject to limits)")
			.value("Velocity", MotorMode::Velocity, "Drive the joint at a constant relative angular velocity")
			.value("Position", MotorMode::Position, "Servo the joint toward a target angle");

		py::class_<RevoluteConstraint, Constraint, std::shared_ptr<RevoluteConstraint>>(m, "RevoluteConstraint")
			.def(py::init([](Object* objectA, Object* objectB) {
			if (!objectA) {
				throw py::value_error("RevoluteConstraint: object_a cannot be None");
			}
			RenderComponent* rcA = objectA->GetComponent<RenderComponent>();
			if (!rcA) {
				throw py::value_error("RevoluteConstraint: object_a has no RenderComponent");
			}

			PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
			PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

			glm::vec3 attachA = rcA->GetCenter();
			glm::vec3 attachB(0.0f);
			if (objectB) {
				if (RenderComponent* rcB = objectB->GetComponent<RenderComponent>())
					attachB = rcB->GetCenter();
				else if (EditorRenderComponent* ercB = objectB->GetComponent<EditorRenderComponent>())
					attachB = ercB->GetCenter();
			}

			return std::make_shared<RevoluteConstraint>(bodyA, bodyB, attachA, attachB);
				}), py::arg("object_a"), py::arg("object_b") = nullptr,
					"Create a revolute (hinge) constraint pinned at object_a's and object_b's "
					"centers by default.\n\n"
					"Example:\n"
					"    ```python\n"
					"    rc = RevoluteConstraint(self.owner, target)\n"
					"    cc.add_constraint(rc)\n"
					"    ```")

			.def(py::init([](Object* objectA, Object* objectB, glm::vec3 attachPointA, glm::vec3 attachPointB) {
			if (!objectA) {
				throw py::value_error("RevoluteConstraint: object_a cannot be None");
			}
			PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
			PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

			auto constraint = std::make_shared<RevoluteConstraint>(bodyA, bodyB, attachPointA, attachPointB);
			constraint->useCenterA = false;
			constraint->useCenterB = false;
			return constraint;
				}), py::arg("object_a"), py::arg("object_b"), py::arg("attach_point_a"), py::arg("attach_point_b"),
					"Create a revolute constraint pinned at explicit local-space attach points "
					"on each object.")
			.def_property("motor_mode",
				[](RevoluteConstraint& self) { return self.motorMode; },
				[](RevoluteConstraint& self, MotorMode mode) { self.motorMode = mode; },
				"Current MotorMode (Off, Velocity, or Position)")
			.def("set_motor_mode", [](RevoluteConstraint& self, MotorMode mode) { self.motorMode = mode; },
				py::arg("mode"),
				"Set motor_mode. See the motor_mode property.")

			.def_property("motor_speed",
				[](RevoluteConstraint& self) { return self.motorSpeed; },
				[](RevoluteConstraint& self, float s) { self.motorSpeed = s; },
				"Target relative angular velocity in radians per second. Only used when "
				"motor_mode is MotorMode.Velocity.")
			.def("set_motor_speed", [](RevoluteConstraint& self, float s) { self.motorSpeed = s; },
				py::arg("motor_speed"),
				"Set motor_speed. See the motor_speed property.")

			.def_property("target_angle",
				[](RevoluteConstraint& self) { return self.targetAngle; },
				[](RevoluteConstraint& self, float a) { self.targetAngle = a; },
				"Target joint angle in radians, relative to the pose the joint had when its angle "
				"tracking started (see angle). Only used when motor_mode is MotorMode.Position.")
			.def("set_target_angle", [](RevoluteConstraint& self, float a) { self.targetAngle = a; },
				py::arg("target_angle"),
				"Set target_angle. See the target_angle property.")

			.def_property("servo_gain",
				[](RevoluteConstraint& self) { return self.servoGain; },
				[](RevoluteConstraint& self, float g) { self.servoGain = std::max(g, 0.0f); },
				"Position-motor gain in 1/s: desired speed = gain * angle error, capped by "
				"max_motor_speed. Clamped to >= 0.")
			.def("set_servo_gain", [](RevoluteConstraint& self, float g) { self.servoGain = std::max(g, 0.0f); },
				py::arg("servo_gain"),
				"Set servo_gain. See the servo_gain property.")

			.def_property("max_motor_speed",
				[](RevoluteConstraint& self) { return self.maxMotorSpeed; },
				[](RevoluteConstraint& self, float s) { self.maxMotorSpeed = std::max(s, 0.0f); },
				"Maximum angular speed (radians per second) the position motor will drive at. "
				"Clamped to >= 0.")
			.def("set_max_motor_speed", [](RevoluteConstraint& self, float s) { self.maxMotorSpeed = std::max(s, 0.0f); },
				py::arg("max_motor_speed"),
				"Set max_motor_speed. See the max_motor_speed property.")

			.def_property("max_motor_torque",
				[](RevoluteConstraint& self) { return self.maxMotorTorque; },
				[](RevoluteConstraint& self, float t) { self.maxMotorTorque = std::max(t, 0.0f); },
				"Maximum torque the motor may apply (either mode). Clamped to >= 0.")
			.def("set_max_motor_torque", [](RevoluteConstraint& self, float t) { self.maxMotorTorque = std::max(t, 0.0f); },
				py::arg("max_motor_torque"),
				"Set max_motor_torque. See the max_motor_torque property.")

			.def("set_velocity_motor", &RevoluteConstraint::SetVelocityMotor,
				py::arg("speed"), py::arg("max_torque"),
				"Enable the motor in velocity mode in one call.\n\n"
				"Example:\n"
				"    ```python\n"
				"    wheel_joint.set_velocity_motor(6.28, 100.0)  # one rev/sec\n"
				"    ```")
			.def("set_position_motor", &RevoluteConstraint::SetPositionMotor,
				py::arg("target_angle"), py::arg("gain"), py::arg("max_speed"), py::arg("max_torque"),
				"Enable the motor in position (servo) mode in one call.\n\n"
				"Example:\n"
				"    ```python\n"
				"    arm_joint.set_position_motor(1.57, 10.0, 5.0, 50.0)\n"
				"    ```")
			.def("disable_motor", &RevoluteConstraint::DisableMotor,
				"Turn the motor off (sets motor_mode to MotorMode.Off)")

			.def_property("limits_enabled",
				[](RevoluteConstraint& self) { return self.limitsEnabled; },
				[](RevoluteConstraint& self, bool e) { self.limitsEnabled = e; },
				"Whether the joint angle is restricted to [lower_limit, upper_limit]")
			.def("set_limits_enabled", [](RevoluteConstraint& self, bool e) { self.limitsEnabled = e; },
				py::arg("limits_enabled"),
				"Set limits_enabled. See the limits_enabled property.")

			.def_property("lower_limit",
				[](RevoluteConstraint& self) { return self.lowerLimit; },
				[](RevoluteConstraint& self, float l) {
					self.lowerLimit = l;
					self.upperLimit = std::max(self.upperLimit, l);
				},
				"Lower joint angle limit in radians, relative to the starting pose. Raising it "
				"above upper_limit pushes upper_limit up with it.")
			.def("set_lower_limit", [](RevoluteConstraint& self, float l) {
			self.lowerLimit = l;
			self.upperLimit = std::max(self.upperLimit, l);
				}, py::arg("lower_limit"),
					"Set lower_limit. See the lower_limit property.")

			.def_property("upper_limit",
				[](RevoluteConstraint& self) { return self.upperLimit; },
				[](RevoluteConstraint& self, float u) {
					self.upperLimit = u;
					self.lowerLimit = std::min(self.lowerLimit, u);
				},
				"Upper joint angle limit in radians, relative to the starting pose. Lowering it "
				"below lower_limit pulls lower_limit down with it.")
			.def("set_upper_limit", [](RevoluteConstraint& self, float u) {
			self.upperLimit = u;
			self.lowerLimit = std::min(self.lowerLimit, u);
				}, py::arg("upper_limit"),
					"Set upper_limit. See the upper_limit property.")

			.def("set_limits", [](RevoluteConstraint& self, float lower, float upper) {
			if (lower > upper) {
				throw py::value_error("set_limits: lower must be <= upper");
			}
			self.SetLimits(lower, upper);
				}, py::arg("lower"), py::arg("upper"),
					"Enable limits and set both bounds (radians) in one call.\n\n"
					"Example:\n"
					"    ```python\n"
					"    door_hinge.set_limits(0.0, 1.57)\n"
					"    ```")
			.def("disable_limits", &RevoluteConstraint::DisableLimits,
				"Disable the joint angle limits")

			.def_property_readonly("angle",
				[](RevoluteConstraint& self) { return self.GetAngle(); },
				"Current joint angle in radians, relative to the pose when tracking began, "
				"unwrapped (can exceed ±pi). Only tracked while a motor or limits are enabled; "
				"stays 0 until the first solver step after enabling either.");

		py::class_<WeldConstraint, Constraint, std::shared_ptr<WeldConstraint>>(m, "WeldConstraint")
			.def(py::init([](Object* objectA, Object* objectB, float angularOffset) {
			if (!objectA) {
				throw py::value_error("WeldConstraint: object_a cannot be None");
			}
			RenderComponent* rcA = objectA->GetComponent<RenderComponent>();
			if (!rcA) {
				throw py::value_error("WeldConstraint: object_a has no RenderComponent");
			}

			PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
			PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

			glm::vec3 attachA = rcA->GetCenter();
			glm::vec3 attachB(0.0f);
			if (objectB) {
				if (RenderComponent* rcB = objectB->GetComponent<RenderComponent>())
					attachB = rcB->GetCenter();
				else if (EditorRenderComponent* ercB = objectB->GetComponent<EditorRenderComponent>())
					attachB = ercB->GetCenter();
			}

			return std::make_shared<WeldConstraint>(bodyA, bodyB, attachA, attachB, angularOffset);
				}), py::arg("object_a"), py::arg("object_b") = nullptr, py::arg("angular_offset") = 0.0f,
					"Create a weld constraint at object_a's and object_b's centers by default, "
					"locking their relative position and rotation.\n\n"
					"Example:\n"
					"    ```python\n"
					"    wc = WeldConstraint(self.owner, target)\n"
					"    cc.add_constraint(wc)\n"
					"    ```")

			.def(py::init([](Object* objectA, Object* objectB, glm::vec3 attachPointA, glm::vec3 attachPointB,
				float angularOffset) {
					if (!objectA) {
						throw py::value_error("WeldConstraint: object_a cannot be None");
					}
					PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
					PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

					auto constraint = std::make_shared<WeldConstraint>(bodyA, bodyB, attachPointA, attachPointB, angularOffset);
					constraint->useCenterA = false;
					constraint->useCenterB = false;
					return constraint;
				}), py::arg("object_a"), py::arg("object_b"), py::arg("attach_point_a"), py::arg("attach_point_b"),
					py::arg("angular_offset") = 0.0f,
					"Create a weld constraint at explicit local-space attach points on each object.")

			.def_property("angular_offset",
				[](WeldConstraint& self) { return self.angularOffset; },
				[](WeldConstraint& self, float a) { self.angularOffset = a; },
				"Fixed rotational offset (radians) maintained between Object A and Object B")
			.def("set_angular_offset", [](WeldConstraint& self, float a) { self.angularOffset = a; },
				py::arg("angular_offset"),
				"Set angular_offset. See the angular_offset property.");

		py::class_<PrismaticConstraint, Constraint, std::shared_ptr<PrismaticConstraint>>(m, "PrismaticConstraint")
			.def(py::init([](Object* objectA, Object* objectB, glm::vec3 dir) {
			if (!objectA) {
				throw py::value_error("PrismaticConstraint: object_a cannot be None");
			}
			RenderComponent* rcA = objectA->GetComponent<RenderComponent>();
			if (!rcA) {
				throw py::value_error("PrismaticConstraint: object_a has no RenderComponent");
			}

			PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
			PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

			glm::vec3 attachA = rcA->GetCenter();
			glm::vec3 attachB(0.0f);
			if (objectB) {
				if (RenderComponent* rcB = objectB->GetComponent<RenderComponent>())
					attachB = rcB->GetCenter();
				else if (EditorRenderComponent* ercB = objectB->GetComponent<EditorRenderComponent>())
					attachB = ercB->GetCenter();
			}

			return std::make_shared<PrismaticConstraint>(bodyA, bodyB, attachA, attachB, dir);
				}), py::arg("object_a"), py::arg("object_b") = nullptr, py::arg("dir") = glm::vec3(1.0f, 0.0f, 0.0f),
					"Create a prismatic (slider) constraint at object_a's and object_b's centers "
					"by default, constraining relative motion to the line between them.\n\n"
					"Example:\n"
					"    ```python\n"
					"    pc = PrismaticConstraint(self.owner, target)\n"
					"    cc.add_constraint(pc)\n"
					"    ```")

			.def(py::init([](Object* objectA, Object* objectB, glm::vec3 attachPointA, glm::vec3 attachPointB,
				glm::vec3 dir) {
					if (!objectA) {
						throw py::value_error("PrismaticConstraint: object_a cannot be None");
					}
					PhysicsBody bodyA = PhysicsEngine::getInstance().GetBodyFromObject(objectA);
					PhysicsBody bodyB = objectB ? PhysicsEngine::getInstance().GetBodyFromObject(objectB) : PhysicsBody();

					auto constraint = std::make_shared<PrismaticConstraint>(bodyA, bodyB, attachPointA, attachPointB, dir);
					constraint->useCenterA = false;
					constraint->useCenterB = false;
					return constraint;
				}), py::arg("object_a"), py::arg("object_b"), py::arg("attach_point_a"), py::arg("attach_point_b"),
					py::arg("dir") = glm::vec3(1.0f, 0.0f, 0.0f),
					"Create a prismatic constraint at explicit local-space attach points on each object.")

			.def_property_readonly("dir", [](PrismaticConstraint& self) { return self.dir; },
				"The locked slide direction. Read-only from script — use relock_direction() to update it.")
			.def("relock_direction", [](PrismaticConstraint& self) {
			if (!self.objectA.obj || !self.objectB.obj) {
				throw py::value_error("relock_direction: both object_a and object_b must be set");
			}
			glm::vec3 pA = self.objectA.obj->GetComponent<TransformComponent>()->GetWorldPosition();
			glm::vec3 pB = self.objectB.obj->GetComponent<TransformComponent>()->GetWorldPosition();
			self.dir = pB - pA;
			EngineManager::getInstance().SceneChangeEvent();
				}, "Recompute the locked slide direction from the objects' current world positions "
				"(mirrors the inspector's 'Re-lock direction' button)");
	}

	void RegisterPhysicsComponentBindings(py::module_& m) {
		auto rigidBodyClass = py::class_<RigidBodyComponent>(m, "RigidBodyComponent")
			.def_property("enable",
				[](RigidBodyComponent& self) { return self.Enabled; },
				[](RigidBodyComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active")
			.def("set_enable", &RigidBodyComponent::SetEnabled,
				"Set enable. See the enable property.")

			.def_property("velocity",
				[](RigidBodyComponent& self) { return self.velocity; },
				[](RigidBodyComponent& self, glm::vec3 v) {
					self.velocity = v;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Linear velocity in world units per second")
			.def("set_velocity", [](RigidBodyComponent& self, glm::vec3 v) {
			self.velocity = v;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("velocity"),
					"Set velocity. See the velocity property.")

			.def_property("acceleration",
				[](RigidBodyComponent& self) { return self.netAcceleration; },
				[](RigidBodyComponent& self, glm::vec2 a) { self.netAcceleration = a; },
				"Net acceleration applied every physics step, in addition to any per-frame add_force() calls")
			.def("set_acceleration", [](RigidBodyComponent& self, glm::vec2 a) {
			self.netAcceleration = a;
				}, py::arg("acceleration"),
					"Set acceleration. See the acceleration property.")

			.def_property("angular_velocity",
				[](RigidBodyComponent& self) { return self.angularVelocity; },
				[](RigidBodyComponent& self, float w) {
					self.angularVelocity = w;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Angular velocity in radians per second")
			.def("set_angular_velocity", [](RigidBodyComponent& self, float w) {
			self.angularVelocity = w;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("angular_velocity"),
					"Set angular_velocity. See the angular_velocity property.")

			.def_property("angular_acceleration",
				[](RigidBodyComponent& self) { return self.angularAcceleration; },
				[](RigidBodyComponent& self, float a) { self.angularAcceleration = a; },
				"Angular acceleration in radians per second squared, applied every physics step")
			.def("set_angular_acceleration", [](RigidBodyComponent& self, float a) {
			self.angularAcceleration = a;
				}, py::arg("angular_acceleration"),
					"Set angular_acceleration. See the angular_acceleration property.")

			.def_property("net_force",
				[](RigidBodyComponent& self) { return self.netForceDisplay; },
				[](RigidBodyComponent& self, glm::vec2 f) { self.netForceDisplay = f; },
				"Read-back of the total force accumulated this step, for inspection/debugging. "
				"Use add_force() to actually apply forces.")
			.def("set_net_force", [](RigidBodyComponent& self, glm::vec2 f) {
			self.netForceDisplay = f;
				}, py::arg("net_force"),
					"Set net_force. See the net_force property.")

			.def_property("torque",
				[](RigidBodyComponent& self) { return self.torqueDisplay; },
				[](RigidBodyComponent& self, float t) { self.torqueDisplay = t; },
				"Read-back of the total torque accumulated this step, for inspection/debugging")
			.def("set_torque", [](RigidBodyComponent& self, float t) {
			self.torqueDisplay = t;
				}, py::arg("torque"),
					"Set torque. See the torque property.")

			.def_property("mass",
				[](RigidBodyComponent& self) { return 1.0f / self.inverseMass; },
				[](RigidBodyComponent& self, float mass) {
					if (mass <= 0) mass = 0.001f;
					self.inverseMass = 1.0f / mass;
					EngineManager::getInstance().SceneChangeEvent();
					self.CalculateInertia();
				},
				"Mass of the body. Values <= 0 are clamped to 0.001. Setting this also "
				"recalculates inertia from the current shape.")
			.def("set_mass", [](RigidBodyComponent& self, float mass) {
			if (mass <= 0) mass = 0.001f;
			self.inverseMass = 1.0f / mass;
			EngineManager::getInstance().SceneChangeEvent();
			self.CalculateInertia();
				}, py::arg("mass"),
					"Set mass. See the mass property.")

			.def_property("inverse_mass",
				[](RigidBodyComponent& self) { return self.inverseMass; },
				[](RigidBodyComponent& self, float invMass) {
					self.inverseMass = invMass;
					EngineManager::getInstance().SceneChangeEvent();
					self.CalculateInertia();
				},
				"1/mass. Set this to 0 to make the body immovable/infinite mass. "
				"Setting this also recalculates inertia from the current shape.")
			.def("set_inverse_mass", [](RigidBodyComponent& self, float invMass) {
			self.inverseMass = invMass;
			EngineManager::getInstance().SceneChangeEvent();
			self.CalculateInertia();
				}, py::arg("inverse_mass"),
					"Set inverse_mass. See the inverse_mass property.")

			.def_property("inertia",
				[](RigidBodyComponent& self) { return self.Inertia; },
				[](RigidBodyComponent& self, float inertia) {
					self.Inertia = inertia;
					self.inverseInertia = inertia > 0 ? 1.0f / inertia : 0.0f;
				},
				"Rotational inertia. Setting this directly overrides whatever "
				"recalculate_inertia()/mass changes would otherwise compute.")
			.def("set_inertia", [](RigidBodyComponent& self, float inertia) {
			self.Inertia = inertia;
			self.inverseInertia = inertia > 0 ? 1.0f / inertia : 0.0f;
				}, py::arg("inertia"),
					"Set inertia. See the inertia property.")

			.def_property("inverse_inertia",
				[](RigidBodyComponent& self) { return self.inverseInertia; },
				[](RigidBodyComponent& self, float invInertia) {
					self.inverseInertia = invInertia;
					self.Inertia = invInertia > 0 ? 1.0f / invInertia : 0.0f;
				},
				"1/inertia. Set this to 0 to prevent rotation entirely.")
			.def("set_inverse_inertia", [](RigidBodyComponent& self, float invInertia) {
			self.inverseInertia = invInertia;
			self.Inertia = invInertia > 0 ? 1.0f / invInertia : 0.0f;
				}, py::arg("inverse_inertia"),
					"Set inverse_inertia. See the inverse_inertia property.")

			.def("recalculate_inertia", &RigidBodyComponent::CalculateInertia,
				"Recompute inertia from the current shape and mass, e.g. after resizing")

			.def_readwrite("linear_damping", &RigidBodyComponent::linearDamping,
				"Fraction of linear velocity lost per second (0 = none, 1 = stops immediately)")
			.def("set_linear_damping", [](RigidBodyComponent& self, float d) { self.linearDamping = d; },
				py::arg("linear_damping"),
				"Set linear_damping. See the linear_damping property.")

			.def_readwrite("angular_damping", &RigidBodyComponent::angularDamping,
				"Fraction of angular velocity lost per second (0 = none, 1 = stops immediately)")
			.def("set_angular_damping", [](RigidBodyComponent& self, float d) { self.angularDamping = d; },
				py::arg("angular_damping"),
				"Set angular_damping. See the angular_damping property.")

			.def("add_force", &RigidBodyComponent::AddForce, py::arg("force"),
				"Apply a force through the center of mass")
			.def("add_force_at_world_point", &RigidBodyComponent::AddForceAtPoint,
				py::arg("force"), py::arg("point"),
				"Apply a force at a point given in world coordinates")
			.def("add_force_at_local_point", &RigidBodyComponent::AddForceAtBodyPoint,
				py::arg("force"), py::arg("point"),
				"Apply a force at a point given in this object's local/model coordinates");

		EnableGetComponent<RigidBodyComponent>(rigidBodyClass);
		EnableHasComponent<RigidBodyComponent>(rigidBodyClass);
		RegisterComponentGetter<RigidBodyComponent>(rigidBodyClass);
		EnableGetOwner<RigidBodyComponent>(rigidBodyClass);
		RegisterComponentRemover<RigidBodyComponent>(rigidBodyClass);
		RegisterComponentAdder<RigidBodyComponent>(rigidBodyClass,
			[](Object& obj) {
				return std::make_unique<RigidBodyComponent>(&obj);
			});
		EnableAddComponent<RigidBodyComponent>(rigidBodyClass);
		EnableRemoveComponent<RigidBodyComponent>(rigidBodyClass);
		EnableAddObject<RigidBodyComponent>(rigidBodyClass);
		EnableAddChild<RigidBodyComponent>(rigidBodyClass);
		EnableRemoveObject<RigidBodyComponent>(rigidBodyClass);

		auto softBodyClass = py::class_<SoftBodyComponent>(m, "SoftBodyComponent")
			.def_property("enable",
				[](SoftBodyComponent& self) { return self.Enabled; },
				[](SoftBodyComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active")
			.def("set_enable", &SoftBodyComponent::SetEnabled,
				"Set enable. See the enable property.")

			.def_property("mass",
				[](SoftBodyComponent& self) { return 1.0f / self.inverseMass; },
				[](SoftBodyComponent& self, float mass) {
					if (mass <= 0.0f) return;
					self.inverseMass = 1.0f / mass;
					float unitInvMass = (float)self.MassAggregate.size() / mass;
					for (int i = 0; i < self.MassAggregate.size(); i++)
						self.MassAggregate[i]->inverseMass = unitInvMass;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Total mass of the soft body. Values <= 0 are ignored. Setting this "
				"redistributes mass evenly across every point mass.")
			.def("set_mass", [](SoftBodyComponent& self, float mass) {
			if (mass <= 0.0f) return;
			self.inverseMass = 1.0f / mass;
			float unitInvMass = (float)self.MassAggregate.size() / mass;
			for (int i = 0; i < self.MassAggregate.size(); i++)
				self.MassAggregate[i]->inverseMass = unitInvMass;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("mass"),
					"Set mass. See the mass property.")

			.def_property("inverse_mass",
				[](SoftBodyComponent& self) { return self.inverseMass; },
				[](SoftBodyComponent& self, float invMass) {
					self.inverseMass = invMass;
					float unitInvMass = invMass * (float)self.MassAggregate.size();
					for (int i = 0; i < self.MassAggregate.size(); i++)
						self.MassAggregate[i]->inverseMass = unitInvMass;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"1/mass for the whole soft body. Setting this redistributes evenly across "
				"every point mass, same as the mass property.")
			.def("set_inverse_mass", [](SoftBodyComponent& self, float invMass) {
			self.inverseMass = invMass;
			float unitInvMass = invMass * (float)self.MassAggregate.size();
			for (int i = 0; i < self.MassAggregate.size(); i++)
				self.MassAggregate[i]->inverseMass = unitInvMass;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("inverse_mass"),
					"Set inverse_mass. See the inverse_mass property.")

			.def_property("velocity",
				[](SoftBodyComponent& self) { return self.velocity; },
				[](SoftBodyComponent& self, glm::vec3 v) {
					self.velocity = v;
					if (self.CenterPM) self.CenterPM->velocity = v;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Bulk velocity applied to the soft body's center point mass")
			.def("set_velocity", [](SoftBodyComponent& self, glm::vec3 v) {
			self.velocity = v;
			if (self.CenterPM) self.CenterPM->velocity = v;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("velocity"),
					"Set velocity. See the velocity property.")

			.def_property_readonly("acceleration", [](SoftBodyComponent& self) {
			if (!self.CenterPM) return glm::vec3(0.0f);
			return PhysicsEngine::PS().gravity + self.CenterPM->acceleration;
				},
				"Current acceleration of the center point mass (gravity + accumulated forces)")

			.def_property("stiffness",
				[](SoftBodyComponent& self) { return self.stiffness; },
				[](SoftBodyComponent& self, float s) {
					self.stiffness = s;
					float compliance = (s > 0.0f) ? (1.0f / s) : 0.0f;
					for (auto* spring : self.springs) spring->compliance = compliance;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"How strongly internal springs resist deformation. Higher values make the "
				"body feel more rigid.")
			.def("set_stiffness", [](SoftBodyComponent& self, float s) {
			self.stiffness = s;
			float compliance = (s > 0.0f) ? (1.0f / s) : 0.0f;
			for (auto* spring : self.springs) spring->compliance = compliance;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("stiffness"),
					"Set stiffness. See the stiffness property.")

			.def_property("damping",
				[](SoftBodyComponent& self) { return self.damping; },
				[](SoftBodyComponent& self, float d) {
					self.damping = d;
					for (auto* spring : self.springs) spring->damping = d;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Damping applied to internal springs, reducing jiggle/oscillation")
			.def("set_damping", [](SoftBodyComponent& self, float d) {
			self.damping = d;
			for (auto* spring : self.springs) spring->damping = d;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("damping"),
					"Set damping. See the damping property.")

			.def_property("gas_pressure_enabled",
				[](SoftBodyComponent& self) { return self.useGasPressure; },
				[](SoftBodyComponent& self, bool enabled) {
					self.useGasPressure = enabled;
					EngineManager::getInstance().SceneChangeEvent();
					self.RebuildMassAggregate();
				},
				"Enable gas pressure mode, which pushes the body's outline outward to "
				"maintain internal volume (balloon-like)")
			.def("set_gas_pressure_enabled", [](SoftBodyComponent& self, bool enabled) {
			self.useGasPressure = enabled;
			EngineManager::getInstance().SceneChangeEvent();
			self.RebuildMassAggregate();
				}, py::arg("enabled"),
					"Enable gas pressue mode")

			.def_property("gas_amount",
				[](SoftBodyComponent& self) { return self.gasAmount; },
				[](SoftBodyComponent& self, float amount) {
					self.gasAmount = amount;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Amount of internal gas pressure applied when gas_pressure_enabled is True. "
				"Higher values push outward more strongly.")
			.def("set_gas_amount", [](SoftBodyComponent& self, float amount) {
			self.gasAmount = amount;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("gas_amount"),
					"Set gas_amount. See the gas_amount property.")
			.def_property_readonly("point_mass_count", [](SoftBodyComponent& self) {
			return self.MassAggregate.size();
				}, "Number of point masses making up this soft body, including the center point mass")

			.def("get_point_mass", [](SoftBodyComponent& self, int index) -> PointMass* {
			if (index < 0 || index >= (int)self.MassAggregate.size())
				throw py::index_error("get_point_mass: index out of range");
			return self.MassAggregate[index].get();
				}, py::arg("index"), py::return_value_policy::reference,
					"Get a point mass by index. Index (size - 1) is always the center point mass.")

			.def_property_readonly("mass_aggregate", [](SoftBodyComponent& self) {
			std::vector<PointMass*> result;
			result.reserve(self.MassAggregate.size());
			for (auto& pm : self.MassAggregate) result.push_back(pm.get());
			return result;
				}, py::return_value_policy::reference,
				"All point masses in this soft body, in order (the last one is always the center)")

			.def_property_readonly("center_point_mass", [](SoftBodyComponent& self) -> PointMass* {
			return self.CenterPM;
				}, py::return_value_policy::reference,
				"The center point mass of this soft body")

			.def("add_force", &SoftBodyComponent::AddForce, py::arg("force"),
				"Apply a uniform force across every point mass in the soft body")
			.def("add_force_at_center", &SoftBodyComponent::AddForceAtCenter, py::arg("force"),
				"Apply a force to the center point mass only")
			.def("add_force_at_world_point", &SoftBodyComponent::AddForceAtWorldPoint,
				py::arg("force"), py::arg("point"),
				"Apply a force distributed across the point masses nearest the given world-space point")
			.def("add_force_at_local_point", &SoftBodyComponent::AddForceAtLocalPoint,
				py::arg("force"), py::arg("point"),
				"Apply a force distributed across the point masses nearest the given local/model-space point")

			.def("add_point_mass", [](SoftBodyComponent& self, glm::vec3 localPoint) {
			self.AddPointMass(localPoint);
				}, py::arg("local_point"),
					"Add a new point mass at the given local/model position");

		EnableGetComponent<SoftBodyComponent>(softBodyClass);
		EnableHasComponent<SoftBodyComponent>(softBodyClass);
		RegisterComponentGetter<SoftBodyComponent>(softBodyClass);
		EnableGetOwner<SoftBodyComponent>(softBodyClass);
		RegisterComponentRemover<SoftBodyComponent>(softBodyClass);
		RegisterComponentAdder<SoftBodyComponent>(softBodyClass,
			[](Object& obj) {
				return std::make_unique<SoftBodyComponent>(&obj);
			});
		EnableAddComponent<SoftBodyComponent>(softBodyClass);
		EnableRemoveComponent<SoftBodyComponent>(softBodyClass);
		EnableAddObject<SoftBodyComponent>(softBodyClass);
		EnableAddChild<SoftBodyComponent>(softBodyClass);
		EnableRemoveObject<SoftBodyComponent>(softBodyClass);


		auto fluidClass = py::class_<FluidComponent>(m, "FluidComponent")
			.def_property("enable",
				[](FluidComponent& self) { return self.Enabled; },
				[](FluidComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active")
			.def("set_enable", &FluidComponent::SetEnabled,
				"Set enable. See the enable property.")

			.def_property("color",
				[](FluidComponent& self) { return self.color; },
				[](FluidComponent& self, glm::vec4 c) {
					self.color = c;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Fill color (RGBA, 0-1) of the rendered fluid surface")
			.def("set_color", [](FluidComponent& self, glm::vec4 c) {
			self.color = c;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("color"),
					"Set color. See the color property.")

			.def_property("outline_color",
				[](FluidComponent& self) { return self.outlineColor; },
				[](FluidComponent& self, glm::vec4 c) {
					self.outlineColor = c;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Color (RGBA, 0-1) of the fluid's rendered outline")
			.def("set_outline_color", [](FluidComponent& self, glm::vec4 c) {
			self.outlineColor = c;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("outline_color"),
					"Set outline_color. See the outline_color property.")

			.def_property("particle_radius",
				[](FluidComponent& self) { return self.particleRadius; },
				[](FluidComponent& self, float r) {
					self.particleRadius = std::max(0.0001f, r);
					self.RebuildDensityQuadGeometry();
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Visual radius of each rendered fluid particle. Clamped to a small positive minimum.")
			.def("set_particle_radius", [](FluidComponent& self, float r) {
			self.particleRadius = std::max(0.0001f, r);
			self.RebuildDensityQuadGeometry();
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("particle_radius"),
					"Set particle_radius. See the particle_radius property.")

			.def_property("metaball_threshold",
				[](FluidComponent& self) { return self.metaballThreshold; },
				[](FluidComponent& self, float t) { self.metaballThreshold = t; },
				"Density threshold at which the metaball surface renderer considers the "
				"fluid 'present'. Lower values merge particles into a smoother blob.")
			.def("set_metaball_threshold", [](FluidComponent& self, float t) { self.metaballThreshold = t; },
				py::arg("metaball_threshold"),
				"Set metaball_threshold. See the metaball_threshold property.")

			.def_property("metaball_edge_soft",
				[](FluidComponent& self) { return self.metaballEdgeSoft; },
				[](FluidComponent& self, float s) { self.metaballEdgeSoft = s; },
				"Softness of the metaball surface edge falloff. Higher values give a more gradual, blurred edge.")
			.def("set_metaball_edge_soft", [](FluidComponent& self, float s) { self.metaballEdgeSoft = s; },
				py::arg("metaball_edge_soft"),
				"Set metaball_edge_soft. See the metaball_edge_soft property.")

			.def_property("outline_width_texels",
				[](FluidComponent& self) { return self.outlineWidthTexels; },
				[](FluidComponent& self, float w) { self.outlineWidthTexels = w; },
				"Width of the rendered outline, in texels")
			.def("set_outline_width_texels", [](FluidComponent& self, float w) { self.outlineWidthTexels = w; },
				py::arg("outline_width_texels"),
				"Set outline_width_texels. See the outline_width_texels property.")

			.def_property("desired_particle_count",
				[](FluidComponent& self) { return self.desiredParticleCount; },
				[](FluidComponent& self, int count) {
					self.desiredParticleCount = std::max(1, count);
					self.SeedParticles();
					self.ResizeInstanceBuffer();
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Number of particles to seed when filling the source shape. Changing this "
				"re-seeds the whole fluid, discarding any particles added individually via "
				"add_particle().")
			.def("set_desired_particle_count", [](FluidComponent& self, int count) {
			self.desiredParticleCount = std::max(1, count);
			self.SeedParticles();
			self.ResizeInstanceBuffer();
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("desired_particle_count"),
					"Changing this re-seeds the whole fluid on its source shape, discarding "
					"any particles added individually via add_particle()")

			.def_property("collision_radius",
				[](FluidComponent& self) { return self.collisionRadius; },
				[](FluidComponent& self, float r) {
					self.collisionRadius = std::max(0.0001f, r);
					for (auto* p : self.particles) p->collisionRadius = self.collisionRadius;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Physical collision radius applied to every particle. Clamped to a small "
				"positive minimum. Distinct from particle_radius, which is purely visual.")
			.def("set_collision_radius", [](FluidComponent& self, float r) {
			self.collisionRadius = std::max(0.0001f, r);
			for (auto* p : self.particles) p->collisionRadius = self.collisionRadius;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("collision_radius"),
					"Set collision_radius. See the collision_radius property.")

			.def_property("smoothing_radius",
				[](FluidComponent& self) { return self.smoothingRadius; },
				[](FluidComponent& self, float r) {
					self.smoothingRadius = std::max(0.0001f, r);
					for (auto* p : self.particles) {
						p->smoothingRadius = self.smoothingRadius;
						p->poly6Coeff = PhysicsEngine::getInstance().Poly6Coefficient(self.smoothingRadius);
						p->spikyCoeff = PhysicsEngine::getInstance().SpikyCoefficient(self.smoothingRadius);
					}
					EngineManager::getInstance().SceneChangeEvent();
				},
				"SPH smoothing (kernel) radius used for density/pressure calculations. "
				"Larger values sample a wider neighborhood per particle.")
			.def("set_smoothing_radius", [](FluidComponent& self, float r) {
			self.smoothingRadius = std::max(0.0001f, r);
			for (auto* p : self.particles) {
				p->smoothingRadius = self.smoothingRadius;
				p->poly6Coeff = PhysicsEngine::getInstance().Poly6Coefficient(self.smoothingRadius);
				p->spikyCoeff = PhysicsEngine::getInstance().SpikyCoefficient(self.smoothingRadius);
			}
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("smoothing_radius"),
					"Set smoothing_radius. See the smoothing_radius property.")

			.def_property("epsilon",
				[](FluidComponent& self) { return self.epsilon; },
				[](FluidComponent& self, float e) {
					self.epsilon = std::max(0.0001f, e);
					for (auto* p : self.particles) p->epsilon = self.epsilon;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Relaxation parameter (CFM) for the position-based fluid solver, used to "
				"prevent numerical instability in the density constraint")
			.def("set_epsilon", [](FluidComponent& self, float e) {
			self.epsilon = std::max(0.0001f, e);
			for (auto* p : self.particles) p->epsilon = self.epsilon;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("epsilon"),
					"Set epsilon. See the epsilon property.")

			.def_property("particle_mass",
				[](FluidComponent& self) { return self.particleMass; },
				[](FluidComponent& self, float mass) {
					if (mass <= 0.0f) mass = 0.01f;
					self.particleMass = mass;
					for (auto* p : self.particles) {
						p->mass = mass;
						p->invMass = 1.0f / mass;
					}
				},
				"Mass of each individual particle. Values <= 0 are clamped to 0.01. "
				"Applies to all current particles.")
			.def("set_particle_mass", [](FluidComponent& self, float mass) {
			if (mass <= 0.0f) mass = 0.01f;
			self.particleMass = mass;
			for (auto* p : self.particles) {
				p->mass = mass;
				p->invMass = 1.0f / mass;
			}
				}, py::arg("particle_mass"),
					"Set particle_mass. See the particle_mass property.")

			.def_property("rest_density",
				[](FluidComponent& self) { return self.restDensity; },
				[](FluidComponent& self, float d) {
					if (d <= 0.0f) d = 0.01f;
					self.restDensity = d;
					for (auto* p : self.particles) p->restDensity = d;
				},
				"Target density the fluid solver tries to maintain per particle. Values <= 0 "
				"are clamped to 0.01. Higher values make the fluid behave more incompressibly dense.")
			.def("set_rest_density", [](FluidComponent& self, float d) {
			if (d <= 0.0f) d = 0.01f;
			self.restDensity = d;
			for (auto* p : self.particles) p->restDensity = d;
				}, py::arg("rest_density"),
					"Set rest_density. See the rest_density property.")

			.def_property("viscosity",
				[](FluidComponent& self) { return self.viscosity; },
				[](FluidComponent& self, float v) {
					if (v <= 0.0f) v = 0.01f;
					self.viscosity = v;
					for (auto* p : self.particles) p->viscosity = v;
				},
				"How resistant the fluid is to flowing/shearing. Values <= 0 are clamped to "
				"0.01. Higher values make the fluid feel thicker, like honey.")
			.def("set_viscosity", [](FluidComponent& self, float v) {
			if (v <= 0.0f) v = 0.01f;
			self.viscosity = v;
			for (auto* p : self.particles) p->viscosity = v;
				}, py::arg("viscosity"),
					"Set viscosity. See the viscosity property.")

			.def_property("vorticity_strength",
				[](FluidComponent& self) { return self.vorticityStrength; },
				[](FluidComponent& self, float v) {
					v = std::max(0.0f, v);
					self.vorticityStrength = v;
					for (auto* p : self.particles) p->vorticityEps = v;
				},
				"Strength of vorticity confinement, which restores small-scale swirling "
				"motion that PBF-style solvers tend to damp out. Clamped to >= 0.")
			.def("set_vorticity_strength", [](FluidComponent& self, float v) {
			v = std::max(0.0f, v);
			self.vorticityStrength = v;
			for (auto* p : self.particles) p->vorticityEps = v;
				}, py::arg("vorticity_strength"),
					"Set vorticity_strength. See the vorticity_strength property.")

			.def_property_readonly("particle_count", [](FluidComponent& self) { return self.particles.size(); },
				"Number of particles currently in this fluid")

			.def_property_readonly("particles", [](FluidComponent& self) {
			return self.particles;
				}, py::return_value_policy::reference,
				"All FluidParticle instances currently owned by this component")

			.def("get_particle", [](FluidComponent& self, int index) -> FluidParticle* {
			if (index < 0 || index >= (int)self.particles.size())
				throw py::index_error("get_particle: index out of range");
			return self.particles[index];
				}, py::arg("index"), py::return_value_policy::reference,
					"Get a particle by index")

			.def("add_particle", [](FluidComponent& self, glm::vec3 worldPosition) {
			return self.AddParticle(worldPosition);
				}, py::arg("world_position"), py::return_value_policy::reference,
					"Add a single fluid particle at the given world position.\n\n"
					"Example:\n"
					"    ```python\n"
					"    p = fluid.add_particle(Vector3(0, 2, 0))\n"
					"    ```")

			.def("add_particle", [](FluidComponent& self, Shape shape, int particleCount) {
			return self.AddParticles(shape, particleCount);
				}, py::arg("shape"), py::arg("particle_count"), py::return_value_policy::reference,
					"Seed roughly particle_count particles filling the given shape and add "
					"them to the fluid.\n\n"
					"Example:\n"
					"    ```python\n"
					"    fluid.add_particle(CircleShape(Vector3(0, 3, 0), 1.5), 200)\n"
					"    ```")

			.def("remove_particle", &FluidComponent::RemoveParticle, py::arg("particle"),
				"Remove and delete a specific FluidParticle previously returned by "
				"add_particle(), particles, or get_particle()")

			.def("reseed", [](FluidComponent& self) {
			self.SeedParticles();
			self.ResizeInstanceBuffer();
				}, "Discard all particles (including manually added ones) and re-fill the "
				"shape according to desired_particle_count")

			.def("update_collision_layer_mask", &FluidComponent::UpdateCollisionLayerMask,
				"Sync every particle's collision_layer/collision_mask with this Object's CollisionComponent");

		EnableGetComponent<FluidComponent>(fluidClass);
		EnableHasComponent<FluidComponent>(fluidClass);
		RegisterComponentGetter<FluidComponent>(fluidClass);
		EnableGetOwner<FluidComponent>(fluidClass);
		RegisterComponentRemover<FluidComponent>(fluidClass);
		RegisterComponentAdder<FluidComponent>(fluidClass,
			[](Object& obj) {
				return std::make_unique<FluidComponent>(&obj);
			});
		EnableAddComponent<FluidComponent>(fluidClass);
		EnableRemoveComponent<FluidComponent>(fluidClass);
		EnableAddObject<FluidComponent>(fluidClass);
		EnableAddChild<FluidComponent>(fluidClass);
		EnableRemoveObject<FluidComponent>(fluidClass);

		auto gasClass = py::class_<GasComponent>(m, "GasComponent")
			.def_property("enable",
				[](GasComponent& self) { return self.Enabled; },
				[](GasComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active")
			.def("set_enable", &GasComponent::SetEnabled, py::arg("enable"),
				"Set enable. See the enable property.")

			.def_property("color",
				[](GasComponent& self) { return self.color; },
				[](GasComponent& self, glm::vec4 c) {
					self.color = c;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Core fill color (RGBA, 0-1) of the rendered gas")
			.def("set_color", [](GasComponent& self, glm::vec4 c) {
			self.color = c;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("color"),
					"Set color. See the color property.")

			.def_property("outline_color",
				[](GasComponent& self) { return self.outlineColor; },
				[](GasComponent& self, glm::vec4 c) {
					self.outlineColor = c;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Edge color (RGBA, 0-1) blended in at the metaball surface's edge")
			.def("set_outline_color", [](GasComponent& self, glm::vec4 c) {
			self.outlineColor = c;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("outline_color"),
					"Set outline_color. See the outline_color property.")

			.def_property("particle_radius",
				[](GasComponent& self) { return self.particleRadius; },
				[](GasComponent& self, float r) {
					self.particleRadius = std::max(0.0001f, r);
					self.RebuildDensityQuadGeometry();
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Visual radius of each rendered gas particle's splat quad. Clamped to a small positive minimum.")
			.def("set_particle_radius", [](GasComponent& self, float r) {
			self.particleRadius = std::max(0.0001f, r);
			self.RebuildDensityQuadGeometry();
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("particle_radius"),
					"Set particle_radius. See the particle_radius property.")

			.def_readwrite("metaball_threshold", &GasComponent::metaballThreshold,
				"Density threshold at which the metaball surface renderer considers the gas 'present'")
			.def("set_metaball_threshold", [](GasComponent& self, float t) { self.metaballThreshold = t; },
				py::arg("metaball_threshold"),
				"Set metaball_threshold. See the metaball_threshold property.")

			.def_readwrite("metaball_edge_soft", &GasComponent::metaballEdgeSoft,
				"Softness of the metaball surface edge falloff")
			.def("set_metaball_edge_soft", [](GasComponent& self, float s) { self.metaballEdgeSoft = s; },
				py::arg("metaball_edge_soft"),
				"Set metaball_edge_soft. See the metaball_edge_soft property.")

			.def_readwrite("outline_width_texels", &GasComponent::outlineWidthTexels,
				"Width of the rendered outline, in texels")
			.def("set_outline_width_texels", [](GasComponent& self, float w) { self.outlineWidthTexels = w; },
				py::arg("outline_width_texels"),
				"Set outline_width_texels. See the outline_width_texels property.")

			.def_readwrite("noise_scale", &GasComponent::noiseScale,
				"Spatial scale of the procedural noise applied to the gas surface")
			.def("set_noise_scale", [](GasComponent& self, float s) { self.noiseScale = s; },
				py::arg("noise_scale"),
				"Set noise_scale. See the noise_scale property.")

			.def_readwrite("noise_strength", &GasComponent::noiseStrength,
				"Strength of the procedural noise applied to the gas surface")
			.def("set_noise_strength", [](GasComponent& self, float s) { self.noiseStrength = s; },
				py::arg("noise_strength"),
				"Set noise_strength. See the noise_strength property.")

			.def_readwrite("rise_speed", &GasComponent::riseSpeed,
				"Speed at which the surface noise animates upward, giving a rising-smoke look")
			.def("set_rise_speed", [](GasComponent& self, float s) { self.riseSpeed = s; },
				py::arg("rise_speed"),
				"Set rise_speed. See the rise_speed property.")

			.def_property("desired_particle_count",
				[](GasComponent& self) { return self.desiredParticleCount; },
				[](GasComponent& self, int count) {
					self.desiredParticleCount = std::max(1, count);
					self.SeedParticles();
					self.ResizeInstanceBuffer();
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Number of particles to seed when filling the source shape. Changing this "
				"re-seeds the whole gas, discarding any particles added individually via "
				"add_particle().")
			.def("set_desired_particle_count", [](GasComponent& self, int count) {
			self.desiredParticleCount = std::max(1, count);
			self.SeedParticles();
			self.ResizeInstanceBuffer();
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("desired_particle_count"),
					"Changing this re-seeds the whole gas on its source shape, discarding "
					"any particles added individually via add_particle()")

			.def_property("collision_radius",
				[](GasComponent& self) { return self.collisionRadius; },
				[](GasComponent& self, float r) {
					self.collisionRadius = std::max(0.0001f, r);
					for (auto* p : self.particles) p->collisionRadius = self.collisionRadius;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Physical collision radius applied to every particle. Clamped to a small "
				"positive minimum. Distinct from particle_radius, which is purely visual.")
			.def("set_collision_radius", [](GasComponent& self, float r) {
			self.collisionRadius = std::max(0.0001f, r);
			for (auto* p : self.particles) p->collisionRadius = self.collisionRadius;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("collision_radius"),
					"Set collision_radius. See the collision_radius property.")

			.def_property("smoothing_radius",
				[](GasComponent& self) { return self.smoothingRadius; },
				[](GasComponent& self, float r) {
					self.smoothingRadius = std::max(0.0001f, r);
					for (auto* p : self.particles) {
						p->smoothingRadius = self.smoothingRadius;
						p->poly6Coeff = PhysicsEngine::getInstance().Poly6Coefficient(self.smoothingRadius);
						p->spikyCoeff = PhysicsEngine::getInstance().SpikyCoefficient(self.smoothingRadius);
					}
					EngineManager::getInstance().SceneChangeEvent();
				},
				"SPH smoothing (kernel) radius used for density/pressure calculations")
			.def("set_smoothing_radius", [](GasComponent& self, float r) {
			self.smoothingRadius = std::max(0.0001f, r);
			for (auto* p : self.particles) {
				p->smoothingRadius = self.smoothingRadius;
				p->poly6Coeff = PhysicsEngine::getInstance().Poly6Coefficient(self.smoothingRadius);
				p->spikyCoeff = PhysicsEngine::getInstance().SpikyCoefficient(self.smoothingRadius);
			}
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("smoothing_radius"),
					"Set smoothing_radius. See the smoothing_radius property.")

			.def_property("epsilon",
				[](GasComponent& self) { return self.epsilon; },
				[](GasComponent& self, float e) {
					self.epsilon = std::max(0.0001f, e);
					for (auto* p : self.particles) p->epsilon = self.epsilon;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Relaxation parameter (CFM) for the position-based solver")
			.def("set_epsilon", [](GasComponent& self, float e) {
			self.epsilon = std::max(0.0001f, e);
			for (auto* p : self.particles) p->epsilon = self.epsilon;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("epsilon"),
					"Set epsilon. See the epsilon property.")

			.def_property("particle_mass",
				[](GasComponent& self) { return self.particleMass; },
				[](GasComponent& self, float mass) {
					if (mass <= 0.0f) mass = 0.01f;
					self.particleMass = mass;
					for (auto* p : self.particles) {
						p->mass = mass;
						p->invMass = 1.0f / mass;
					}
				},
				"Mass of each individual particle. Values <= 0 are clamped to 0.01.")
			.def("set_particle_mass", [](GasComponent& self, float mass) {
			if (mass <= 0.0f) mass = 0.01f;
			self.particleMass = mass;
			for (auto* p : self.particles) {
				p->mass = mass;
				p->invMass = 1.0f / mass;
			}
				}, py::arg("particle_mass"),
					"Set particle_mass. See the particle_mass property.")

			.def_property("rest_density",
				[](GasComponent& self) { return self.restDensity; },
				[](GasComponent& self, float d) {
					if (d <= 0.0f) d = 0.01f;
					self.restDensity = d;
					for (auto* p : self.particles) p->restDensity = d;
				},
				"Target ambient density the gas solver tries to maintain per particle")
			.def("set_rest_density", [](GasComponent& self, float d) {
			if (d <= 0.0f) d = 0.01f;
			self.restDensity = d;
			for (auto* p : self.particles) p->restDensity = d;
				}, py::arg("rest_density"),
					"Set rest_density. See the rest_density property.")

			.def_property("viscosity",
				[](GasComponent& self) { return self.viscosity; },
				[](GasComponent& self, float v) {
					if (v <= 0.0f) v = 0.0f;
					self.viscosity = v;
					for (auto* p : self.particles) p->viscosity = v;
				},
				"How resistant the gas is to flowing/shearing")
			.def("set_viscosity", [](GasComponent& self, float v) {
			if (v <= 0.0f) v = 0.0f;
			self.viscosity = v;
			for (auto* p : self.particles) p->viscosity = v;
				}, py::arg("viscosity"),
					"Set viscosity. See the viscosity property.")

			.def_property("vorticity_strength",
				[](GasComponent& self) { return self.vorticityStrength; },
				[](GasComponent& self, float v) {
					v = std::max(0.0f, v);
					self.vorticityStrength = v;
					for (auto* p : self.particles) p->vorticityEps = v;
				},
				"Strength of vorticity confinement, restoring small-scale swirling motion. Clamped to >= 0.")
			.def("set_vorticity_strength", [](GasComponent& self, float v) {
			v = std::max(0.0f, v);
			self.vorticityStrength = v;
			for (auto* p : self.particles) p->vorticityEps = v;
				}, py::arg("vorticity_strength"),
					"Set vorticity_strength. See the vorticity_strength property.")

			.def_property("stiffness",
				[](GasComponent& self) { return self.stiffness; },
				[](GasComponent& self, float s) {
					s = std::max(0.0001f, s);
					self.stiffness = s;
					for (auto* p : self.particles) p->stiffness = s;
				},
				"Equation-of-state stiffness: how strongly the gas resists compression")
			.def("set_stiffness", [](GasComponent& self, float s) {
			s = std::max(0.0001f, s);
			self.stiffness = s;
			for (auto* p : self.particles) p->stiffness = s;
				}, py::arg("stiffness"),
					"Set stiffness. See the stiffness property.")

			.def_property("gamma",
				[](GasComponent& self) { return self.gamma; },
				[](GasComponent& self, float g) {
					g = std::max(0.0001f, g);
					self.gamma = g;
					for (auto* p : self.particles) p->gamma = g;
				},
				"Polytropic exponent used in the gas's equation of state")
			.def("set_gamma", [](GasComponent& self, float g) {
			g = std::max(0.0001f, g);
			self.gamma = g;
			for (auto* p : self.particles) p->gamma = g;
				}, py::arg("gamma"),
					"Set gamma. See the gamma property.")

			.def_property("initial_temperature",
				[](GasComponent& self) { return self.initialTemperature; },
				[](GasComponent& self, float t) {
					self.initialTemperature = t;
					self.SeedParticles();
					self.ResizeInstanceBuffer();
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Temperature newly seeded particles start at. Changing this re-seeds the gas.")
			.def("set_initial_temperature", [](GasComponent& self, float t) {
			self.initialTemperature = t;
			self.SeedParticles();
			self.ResizeInstanceBuffer();
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("initial_temperature"),
					"Set initial_temperature. See the initial_temperature property.")

			.def_property("ambient_temperature",
				[](GasComponent& self) { return self.ambientTemperature; },
				[](GasComponent& self, float t) {
					self.ambientTemperature = t;
					for (auto* p : self.particles) p->ambientTemperature = t;
				},
				"Temperature particles cool/warm toward over time")
			.def("set_ambient_temperature", [](GasComponent& self, float t) {
			self.ambientTemperature = t;
			for (auto* p : self.particles) p->ambientTemperature = t;
				}, py::arg("ambient_temperature"),
					"Set ambient_temperature. See the ambient_temperature property.")

			.def_property("thermal_diffusivity",
				[](GasComponent& self) { return self.thermalDiffusivity; },
				[](GasComponent& self, float d) {
					self.thermalDiffusivity = d;
					for (auto* p : self.particles) p->thermalDiffusivity = d;
				},
				"How quickly heat diffuses between neighboring particles")
			.def("set_thermal_diffusivity", [](GasComponent& self, float d) {
			self.thermalDiffusivity = d;
			for (auto* p : self.particles) p->thermalDiffusivity = d;
				}, py::arg("thermal_diffusivity"),
					"Set thermal_diffusivity. See the thermal_diffusivity property.")

			.def_property("cooling_rate",
				[](GasComponent& self) { return self.coolingRate; },
				[](GasComponent& self, float r) {
					self.coolingRate = r;
					for (auto* p : self.particles) p->coolingRate = r;
				},
				"How quickly particles cool toward ambient_temperature")
			.def("set_cooling_rate", [](GasComponent& self, float r) {
			self.coolingRate = r;
			for (auto* p : self.particles) p->coolingRate = r;
				}, py::arg("cooling_rate"),
					"Set cooling_rate. See the cooling_rate property.")

			.def_property("dissipation_rate",
				[](GasComponent& self) { return self.dissipationRate; },
				[](GasComponent& self, float r) {
					r = std::max(0.0f, r);
					self.dissipationRate = r;
				},
				"Rate at which the gas fades/dissipates over time. Clamped to >= 0.")
			.def("set_dissipation_rate", [](GasComponent& self, float r) {
			r = std::max(0.0f, r);
			self.dissipationRate = r;
				}, py::arg("dissipation_rate"),
					"Set dissipation_rate. See the dissipation_rate property.")

			.def_property("can_dissipate",
				[](GasComponent& self) { return self.canDissipate; },
				[](GasComponent& self, bool c) {
					self.canDissipate = c;
					for (auto* p : self.particles) p->canDissipate = c;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Whether particles shrink and fade away over time. Applies to all current "
				"particles. When False, the other dissipation/wisp settings are ignored.")
			.def("set_can_dissipate", [](GasComponent& self, bool c) {
			self.canDissipate = c;
			for (auto* p : self.particles) p->canDissipate = c;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("can_dissipate"),
					"Set can_dissipate. See the can_dissipate property.")

			.def_property("dissipation_rate",
				[](GasComponent& self) { return self.dissipationRate; },
				[](GasComponent& self, float r) { self.dissipationRate = std::max(0.0f, r); },
				"Exponential rate at which each particle's radius scale decays per second "
				"(only when can_dissipate is True). Clamped to >= 0.")
			.def("set_dissipation_rate", [](GasComponent& self, float r) {
			self.dissipationRate = std::max(0.0f, r);
				}, py::arg("dissipation_rate"),
					"Set dissipation_rate. See the dissipation_rate property.")

			.def_property("min_radius",
				[](GasComponent& self) { return self.minRadius; },
				[](GasComponent& self, float r) { self.minRadius = std::max(0.0001f, r); },
				"Radius scale (0-1, relative to full size) below which a dissipating particle "
				"is removed. Clamped to a small positive minimum.")
			.def("set_min_radius", [](GasComponent& self, float r) {
			self.minRadius = std::max(0.0001f, r);
				}, py::arg("min_radius"),
					"Set min_radius. See the min_radius property.")

			.def_property("dissipation_spread",
				[](GasComponent& self) { return self.dissipationSpread; },
				[](GasComponent& self, float s) { self.dissipationSpread = std::max(0.0f, s); },
				"How strongly dissipating particles drift outward along a random direction "
				"as they shrink. Clamped to >= 0.")
			.def("set_dissipation_spread", [](GasComponent& self, float s) {
			self.dissipationSpread = std::max(0.0f, s);
				}, py::arg("dissipation_spread"),
					"Set dissipation_spread. See the dissipation_spread property.")

			.def_property("max_dissipation_speed",
				[](GasComponent& self) { return self.maxDissipationSpeed; },
				[](GasComponent& self, float s) { self.maxDissipationSpeed = std::max(0.0f, s); },
				"Speed cap applied to particles while they drift outward from dissipation. "
				"Clamped to >= 0.")
			.def("set_max_dissipation_speed", [](GasComponent& self, float s) {
			self.maxDissipationSpeed = std::max(0.0f, s);
				}, py::arg("max_dissipation_speed"),
					"Set max_dissipation_speed. See the max_dissipation_speed property.")

			.def_property("emit_wisps_on_dissipate",
				[](GasComponent& self) { return self.emitWispsOnDissipate; },
				[](GasComponent& self, bool e) { self.emitWispsOnDissipate = e; },
				"Whether a dissipating particle splits into smaller visual-only wisps once "
				"it shrinks past wisp_split_threshold")
			.def("set_emit_wisps_on_dissipate", [](GasComponent& self, bool e) {
			self.emitWispsOnDissipate = e;
				}, py::arg("emit_wisps_on_dissipate"),
					"Set emit_wisps_on_dissipate. See the emit_wisps_on_dissipate property.")

			.def_property("wisp_split_threshold",
				[](GasComponent& self) { return self.wispSplitThreshold; },
				[](GasComponent& self, float t) { self.wispSplitThreshold = glm::clamp(t, 0.0f, 1.0f); },
				"Radius scale (0-1) at or below which a dissipating particle spawns its wisps. "
				"Clamped to [0, 1].")
			.def("set_wisp_split_threshold", [](GasComponent& self, float t) {
			self.wispSplitThreshold = glm::clamp(t, 0.0f, 1.0f);
				}, py::arg("wisp_split_threshold"),
					"Set wisp_split_threshold. See the wisp_split_threshold property.")

			.def_property("wisp_count_per_split",
				[](GasComponent& self) { return self.wispCountPerSplit; },
				[](GasComponent& self, int c) { self.wispCountPerSplit = std::max(0, c); },
				"Number of wisps spawned each time a particle splits. Clamped to >= 0.")
			.def("set_wisp_count_per_split", [](GasComponent& self, int c) {
			self.wispCountPerSplit = std::max(0, c);
				}, py::arg("wisp_count_per_split"),
					"Set wisp_count_per_split. See the wisp_count_per_split property.")

			.def_property("max_dissipation_generations",
				[](GasComponent& self) { return self.maxDissipationGenerations; },
				[](GasComponent& self, int g) { self.maxDissipationGenerations = std::max(0, g); },
				"How many times wisps may themselves split into further wisps. "
				"0 means only original particles split. Clamped to >= 0.")
			.def("set_max_dissipation_generations", [](GasComponent& self, int g) {
			self.maxDissipationGenerations = std::max(0, g);
				}, py::arg("max_dissipation_generations"),
					"Set max_dissipation_generations. See the max_dissipation_generations property.")

			.def("reseed", [](GasComponent& self) {
			self.SeedParticles();
			self.ResizeInstanceBuffer();
				}, "Discard all particles (including manually added ones and wisps) and "
				"re-fill the shape according to desired_particle_count")

			.def_property_readonly("particle_count", [](GasComponent& self) { return self.particles.size(); },
				"Number of particles currently in this gas")

			.def_property_readonly("particles", [](GasComponent& self) {
			return self.particles;
				}, py::return_value_policy::reference,
				"All GasParticle instances currently owned by this component, including "
					"visual-only wisps spawned by dissipation (check GasParticle.is_visual_only)")

			.def("get_particle", [](GasComponent& self, int index) -> GasParticle* {
			if (index < 0 || index >= (int)self.particles.size())
				throw py::index_error("get_particle: index out of range");
			return self.particles[index];
				}, py::arg("index"), py::return_value_policy::reference,
					"Get a particle by index")

			.def("add_particle", [](GasComponent& self, glm::vec3 worldPosition) {
			return self.AddParticle(worldPosition);
				}, py::arg("world_position"), py::return_value_policy::reference,
					"Add a single gas particle at the given world position.\n\n"
					"Example:\n"
					"    ```python\n"
					"    p = gas.add_particle(Vector3(0, 2, 0))\n"
					"    ```")

			.def("add_particle", [](GasComponent& self, Shape shape, int particleCount) {
			return self.AddParticles(shape, particleCount);
				}, py::arg("shape"), py::arg("particle_count"), py::return_value_policy::reference,
					"Seed roughly particle_count particles filling the given shape and add "
					"them to the gas.\n\n"
					"Example:\n"
					"    ```python\n"
					"    gas.add_particle(CircleShape(Vector3(0, 3, 0), 1.5), 200)\n"
					"    ```")

			.def("remove_particle", &GasComponent::RemoveParticle, py::arg("particle"),
				"Remove and delete a specific GasParticle previously returned by "
				"add_particle(), particles, or get_particle()")

			.def("update_collision_layer_mask", &GasComponent::UpdateCollisionLayerMask,
				"Sync every particle's collision_layer/collision_mask with this Object's CollisionComponent");

		EnableGetComponent<GasComponent>(gasClass);
		EnableHasComponent<GasComponent>(gasClass);
		RegisterComponentGetter<GasComponent>(gasClass);
		EnableGetOwner<GasComponent>(gasClass);
		RegisterComponentRemover<GasComponent>(gasClass);
		RegisterComponentAdder<GasComponent>(gasClass,
			[](Object& obj) {
				return std::make_unique<GasComponent>(&obj);
			});
		EnableAddComponent<GasComponent>(gasClass);
		EnableRemoveComponent<GasComponent>(gasClass);
		EnableAddObject<GasComponent>(gasClass);
		EnableAddChild<GasComponent>(gasClass);
		EnableRemoveObject<GasComponent>(gasClass);

		auto constraintComponentClass = py::class_<ConstraintComponent>(m, "ConstraintComponent")
			.def_property_readonly("constraints", [](ConstraintComponent& self) {
			return self.appliedConstraints;
				}, "Constraints this object owns (as Object A)")
			.def_property_readonly("mirrored_constraints", [](ConstraintComponent& self) {
			return self.mirroredConstraints;
				}, py::return_value_policy::reference,
				"Constraints another object owns where this object is Object B. Read-only from here — "
					"modify them via their owner's ConstraintComponent instead.")

			.def("add_constraint", &ConstraintComponent::AddConstraint, py::arg("constraint"),
				"Register a constraint (e.g. a DistanceConstraint) with this object and the physics "
				"engine.\n\n"
				"Example:\n"
				"    ```python\n"
				"    cc.add_constraint(DistanceConstraint(self.owner, target, 5.0))\n"
				"    ```")

			.def("remove_constraint", py::overload_cast<Constraint*>(&ConstraintComponent::RemoveConstraint),
				py::arg("constraint"),
				"Remove a constraint by reference")
			.def("remove_constraint", py::overload_cast<std::size_t>(&ConstraintComponent::RemoveConstraint),
				py::arg("index"),
				"Remove a constraint by its index in constraints")

			.def("get_constraint_count", [](ConstraintComponent& self) { return self.appliedConstraints.size(); },
				"Number of constraints this object owns");

		EnableGetComponent<ConstraintComponent>(constraintComponentClass);
		EnableHasComponent<ConstraintComponent>(constraintComponentClass);
		RegisterComponentGetter<ConstraintComponent>(constraintComponentClass);
		EnableGetOwner<ConstraintComponent>(constraintComponentClass);
		RegisterComponentRemover<ConstraintComponent>(constraintComponentClass);
		RegisterComponentAdder<ConstraintComponent>(constraintComponentClass,
			[](Object& obj) {
				return std::make_unique<ConstraintComponent>(&obj);
			});
		EnableAddComponent<ConstraintComponent>(constraintComponentClass);
		EnableRemoveComponent<ConstraintComponent>(constraintComponentClass);
		EnableAddObject<ConstraintComponent>(constraintComponentClass);
		EnableAddChild<ConstraintComponent>(constraintComponentClass);
		EnableRemoveObject<ConstraintComponent>(constraintComponentClass);

		auto fractureClass = py::class_<FractureComponent>(m, "FractureComponent")
			.def_property("fracturable",
				[](FractureComponent& self) { return self.fracturable; },
				[](FractureComponent& self, bool f) {
					self.fracturable = f;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Whether this object can fracture at all, either from impacts or via "
				"fracture()/fracture_at_world_point()")
			.def("set_fracturable", [](FractureComponent& self, bool f) {
			self.fracturable = f;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("fracturable"),
					"Set fracturable. See the fracturable property.")

			.def_property("impulse_threshold",
				[](FractureComponent& self) { return self.impulseThreshold; },
				[](FractureComponent& self, float t) {
					self.impulseThreshold = t;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Minimum collision impulse required to trigger an automatic fracture")
			.def("set_impulse_threshold", [](FractureComponent& self, float t) {
			self.impulseThreshold = t;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("impulse_threshold"),
					"Set impulse_threshold. See the impulse_threshold property.")

			.def_property("shard_count",
				[](FractureComponent& self) { return self.shardCount; },
				[](FractureComponent& self, int c) {
					self.shardCount = c;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Target number of shards produced by a fracture")
			.def("set_shard_count", [](FractureComponent& self, int c) {
			self.shardCount = c;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("shard_count"),
					"Set shard_count. See the shard_count property.")

			.def_property("min_fragment_area",
				[](FractureComponent& self) { return self.minFragmentArea; },
				[](FractureComponent& self, float a) {
					self.minFragmentArea = a;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Fragments smaller than this area (in world units squared) are discarded "
				"rather than spawned as shards")
			.def("set_min_fragment_area", [](FractureComponent& self, float a) {
			self.minFragmentArea = a;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("min_fragment_area"),
					"Set min_fragment_area. See the min_fragment_area property.")

			.def_property("max_fracture_generations",
				[](FractureComponent& self) { return self.maxFractureGenerations; },
				[](FractureComponent& self, int g) {
					self.maxFractureGenerations = g;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Maximum number of times a shard produced by this object (or its "
				"descendants) may itself fracture again. See the generation property.")
			.def("set_max_fracture_generations", [](FractureComponent& self, int g) {
			self.maxFractureGenerations = g;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("max_fracture_generations"),
					"Set max_fracture_generations. See the max_fracture_generations property.")

			.def_property_readonly("generation", [](FractureComponent& self) { return self.generation; },
				"How many times this object (or its source ancestor) has already fractured")

			.def_property("rest_density",
				[](FractureComponent& self) { return self.restDensity; },
				[](FractureComponent& self, float d) {
					self.restDensity = d;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Density used to compute mass for newly-created shards, based on their fragment area")
			.def("set_rest_density", [](FractureComponent& self, float d) {
			self.restDensity = d;
			EngineManager::getInstance().SceneChangeEvent();
				}, py::arg("rest_density"),
					"Set rest_density. See the rest_density property.")

			.def("fracture", [](FractureComponent& self) {
			glm::vec3 worldPoint = self.parent->GetComponent<TransformComponent>()->GetWorldPosition();
			PhysicsEngine::getInstance().FractureObject(self.parent, worldPoint);
				}, "Immediately fracture this object into shards at its own center.\n\n"
				"Example:\n"
					"    ```python\n"
					"    self.get_component(FractureComponent).fracture()\n"
					"    ```")

			.def("fracture_at_world_point", [](FractureComponent& self, glm::vec3 worldPoint) {
			PhysicsEngine::getInstance().FractureObject(self.parent, worldPoint);
				}, py::arg("world_point"),
					"Immediately fracture this object into shards, using worldPoint (world-space) "
					"as the impact point that seeds the fracture pattern.\n\n"
					"Example:\n"
					"    ```python\n"
					"    fc.fracture_at_world_point(hit.point)\n"
					"    ```")

			.def("fracture_at_local_point", [](FractureComponent& self, glm::vec3 localPoint) {
			glm::vec3 worldPoint = self.parent->GetComponent<TransformComponent>()->ProjectToWorld(localPoint);
			PhysicsEngine::getInstance().FractureObject(self.parent, worldPoint);
				}, py::arg("local_point"),
					"Immediately fracture this object into shards, using localPoint (in this "
					"object's local/model space) as the impact point that seeds the fracture "
					"pattern.\n\n"
					"Example:\n"
					"    ```python\n"
					"    fc.fracture_at_local_point(Vector3(0.5, 0, 0))\n"
					"    ```");

		EnableGetComponent<FractureComponent>(fractureClass);
		EnableHasComponent<FractureComponent>(fractureClass);
		RegisterComponentGetter<FractureComponent>(fractureClass);
		EnableGetOwner<FractureComponent>(fractureClass);
		RegisterComponentRemover<FractureComponent>(fractureClass);
		RegisterComponentAdder<FractureComponent>(fractureClass,
			[](Object& obj) {
				return std::make_unique<FractureComponent>(&obj);
			});
		EnableAddComponent<FractureComponent>(fractureClass);
		EnableRemoveComponent<FractureComponent>(fractureClass);
		EnableAddObject<FractureComponent>(fractureClass);
		EnableAddChild<FractureComponent>(fractureClass);
		EnableRemoveObject<FractureComponent>(fractureClass);
	}

	void SetVirtualFontPath(std::string& target, const std::string& path, const char* fnName) {
		if (!path.empty() && !FileManager::getInstance().VirtualPathExists(path)) {
			Console::AddMessage(Console::MessageType::Error,
				std::string(fnName) + ": resource not found: " + path);
			return;
		}
		target = path;
	}

	void SetPanelTexturePath(PanelComponent& self, const std::string& virtualPath, const char* fnName) {
		if (virtualPath.empty()) {
			self.texturePath.clear();
			return;
		}
		if (!FileManager::getInstance().VirtualPathExists(virtualPath)) {
			Console::AddMessage(Console::MessageType::Error,
				std::string(fnName) + ": resource not found: " + virtualPath);
			return;
		}
		self.texturePath = FileManager::getInstance().VirtualToAbsolute(virtualPath).string();
	}

	std::function<void()> WrapPyButtonCallback(py::function func, std::string what) {
		auto holder = std::shared_ptr<py::function>(
			new py::function(std::move(func)),
			[](py::function* f) {
				py::gil_scoped_acquire gil;
				delete f;
			});

		return [holder, what = std::move(what)]() {
			py::gil_scoped_acquire gil;
			try { (*holder)(); }
			catch (const py::error_already_set& e) {
				Console::AddMessage(Console::MessageType::Error, what + " callback error: " + e.what());
			}
			};
	}

	int AddButtonCallback(ButtonComponent& self, ButtonComponent::ButtonEvent event,
		py::function func, const char* what) {
		return self.AddCallback(event, WrapPyButtonCallback(std::move(func), what));
	}

	void SetTexturePathChecked(std::string& target, const std::string& virtualPath, const char* fnName) {
		if (virtualPath.empty()) {
			target.clear();
			return;
		}
		if (!FileManager::getInstance().VirtualPathExists(virtualPath)) {
			Console::AddMessage(Console::MessageType::Error,
				std::string(fnName) + ": resource not found: " + virtualPath);
			return;
		}
		target = FileManager::getInstance().VirtualToAbsolute(virtualPath).string();
	}

	void RegisterGUIComponentBindings(py::module_& m) {
		py::enum_<CanvasComponent::RenderMode>(m, "CanvasRenderMode",
			"How a CanvasComponent is rendered")
			.value("ScreenSpace", CanvasComponent::RenderMode::ScreenSpace, "Drawn as an overlay on the screen")
			.value("WorldSpace", CanvasComponent::RenderMode::WorldSpace, "Not implemented yet");

		py::enum_<CanvasComponent::ScaleMode>(m, "CanvasScaleMode",
			"How a CanvasComponent scales its UI with the viewport size")
			.value("ConstantPixelSize", CanvasComponent::ScaleMode::ConstantPixelSize,
				"UI is scaled by a fixed constant_scale regardless of viewport size")
			.value("ScaleWithScreen", CanvasComponent::ScaleMode::ScaleWithScreen,
				"UI scales relative to reference_resolution, blended by match_width_or_height");

		auto canvasClass = py::class_<CanvasComponent>(m, "CanvasComponent",
			"Root of a UI hierarchy. Child Objects with a RectTransformComponent are laid out "
			"relative to this canvas.")
			.def_property("enable",
				[](CanvasComponent& self) { return self.Enabled; },
				[](CanvasComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active")
			.def("set_enable", &CanvasComponent::SetEnabled, py::arg("enable"),
				"Set enable. See the enable property.")

			.def_property("render_mode",
				[](CanvasComponent& self) { return self.renderMode; },
				[](CanvasComponent& self, CanvasComponent::RenderMode mode) {
					self.renderMode = mode;
					self.layoutDirty = true;
				},
				"CanvasRenderMode. Only ScreenSpace is currently implemented.")
			.def("set_render_mode", [](CanvasComponent& self, CanvasComponent::RenderMode mode) {
			self.renderMode = mode;
			self.layoutDirty = true;
				}, py::arg("render_mode"),
					"Set render_mode. See the render_mode property.")

			.def_property("sort_order",
				[](CanvasComponent& self) { return self.sortOrder; },
				[](CanvasComponent& self, int order) {
					self.sortOrder = order;
					CanvasComponent::SortCanvases();
				},
				"Draw order between canvases. Higher values draw on top.")
			.def("set_sort_order", [](CanvasComponent& self, int order) {
			self.sortOrder = order;
			CanvasComponent::SortCanvases();
				}, py::arg("sort_order"),
					"Set sort_order. See the sort_order property.")

			.def_property("scale_mode",
				[](CanvasComponent& self) { return self.scaleMode; },
				[](CanvasComponent& self, CanvasComponent::ScaleMode mode) {
					self.scaleMode = mode;
					self.layoutDirty = true;
				},
				"CanvasScaleMode controlling how the UI scales with the viewport")
			.def("set_scale_mode", [](CanvasComponent& self, CanvasComponent::ScaleMode mode) {
			self.scaleMode = mode;
			self.layoutDirty = true;
				}, py::arg("scale_mode"),
					"Set scale_mode. See the scale_mode property.")

			.def_property("reference_resolution",
				[](CanvasComponent& self) { return self.referenceResolution; },
				[](CanvasComponent& self, glm::vec2 res) {
					self.referenceResolution = glm::max(res, glm::vec2(1.0f));
					self.layoutDirty = true;
				},
				"Design resolution (Vector2, pixels) used by CanvasScaleMode.ScaleWithScreen. "
				"Components are clamped to >= 1.")
			.def("set_reference_resolution", [](CanvasComponent& self, glm::vec2 res) {
			self.referenceResolution = glm::max(res, glm::vec2(1.0f));
			self.layoutDirty = true;
				}, py::arg("reference_resolution"),
					"Set reference_resolution. See the reference_resolution property.")

			.def_property("match_width_or_height",
				[](CanvasComponent& self) { return self.matchWidthOrHeight; },
				[](CanvasComponent& self, float m) {
					self.matchWidthOrHeight = glm::clamp(m, 0.0f, 1.0f);
					self.layoutDirty = true;
				},
				"0-1 blend between matching the reference width (0) and height (1) when "
				"scale_mode is ScaleWithScreen. Clamped to [0, 1].")
			.def("set_match_width_or_height", [](CanvasComponent& self, float m) {
			self.matchWidthOrHeight = glm::clamp(m, 0.0f, 1.0f);
			self.layoutDirty = true;
				}, py::arg("match_width_or_height"),
					"Set match_width_or_height. See the match_width_or_height property.")

			.def_property("constant_scale",
				[](CanvasComponent& self) { return self.constantScale; },
				[](CanvasComponent& self, float s) {
					self.constantScale = std::max(s, 0.01f);
					self.layoutDirty = true;
				},
				"UI scale factor used by CanvasScaleMode.ConstantPixelSize. Clamped to >= 0.01.")
			.def("set_constant_scale", [](CanvasComponent& self, float s) {
			self.constantScale = std::max(s, 0.01f);
			self.layoutDirty = true;
				}, py::arg("constant_scale"),
					"Set constant_scale. See the constant_scale property.")

			.def_property_readonly("canvas_size",
				[](CanvasComponent& self) { return self.GetCanvasSize(); },
				"Current size of the canvas in canvas units (viewport size / scale_factor). "
				"Updated by the engine each frame.")
			.def_property_readonly("scale_factor",
				[](CanvasComponent& self) { return self.scaleFactor; },
				"Current pixels-per-canvas-unit scale (read-only)");

		EnableGetComponent<CanvasComponent>(canvasClass);
		EnableHasComponent<CanvasComponent>(canvasClass);
		RegisterComponentGetter<CanvasComponent>(canvasClass);
		EnableGetOwner<CanvasComponent>(canvasClass);
		RegisterComponentRemover<CanvasComponent>(canvasClass);
		RegisterComponentAdder<CanvasComponent>(canvasClass,
			[](Object& obj) { return std::make_unique<CanvasComponent>(&obj); });
		EnableAddComponent<CanvasComponent>(canvasClass);
		EnableRemoveComponent<CanvasComponent>(canvasClass);
		EnableAddObject<CanvasComponent>(canvasClass);
		EnableAddChild<CanvasComponent>(canvasClass);
		EnableRemoveObject<CanvasComponent>(canvasClass);

		py::enum_<AnchorPreset>(m, "AnchorPreset",
			"Common anchor layouts for a RectTransformComponent")
			.value("Custom", AnchorPreset::Custom, "Anchors don't match any preset")
			.value("Center", AnchorPreset::Center)
			.value("TopLeft", AnchorPreset::TopLeft)
			.value("TopCenter", AnchorPreset::TopCenter)
			.value("TopRight", AnchorPreset::TopRight)
			.value("BottomLeft", AnchorPreset::BottomLeft)
			.value("BottomCenter", AnchorPreset::BottomCenter)
			.value("BottomRight", AnchorPreset::BottomRight)
			.value("FullRect", AnchorPreset::FullRect)
			.value("CenterLeft", AnchorPreset::CenterLeft)
			.value("CenterRight", AnchorPreset::CenterRight)
			.value("LeftWide", AnchorPreset::LeftWide)
			.value("TopWide", AnchorPreset::TopWide)
			.value("RightWide", AnchorPreset::RightWide)
			.value("BottomWide", AnchorPreset::BottomWide)
			.value("VCenterWide", AnchorPreset::VCenterWide)
			.value("HCenterWide", AnchorPreset::HCenterWide);

		py::enum_<RectSide>(m, "RectSide", "One edge of a UI rect")
			.value("Left", RectSide::Left)
			.value("Top", RectSide::Top)
			.value("Right", RectSide::Right)
			.value("Bottom", RectSide::Bottom);

		py::enum_<GrowDirection>(m, "GrowDirection",
			"Which way a rect expands when min_size is larger than its anchored size")
			.value("Begin", GrowDirection::Begin, "Grow toward the left/top")
			.value("End", GrowDirection::End, "Grow toward the right/bottom")
			.value("Both", GrowDirection::Both, "Grow equally in both directions");

		py::enum_<PresetResizeMode>(m, "PresetResizeMode",
			"How set_anchors_and_offsets_preset() sizes the rect")
			.value("MinSize", PresetResizeMode::MinSize, "Use min_size")
			.value("KeepWidth", PresetResizeMode::KeepWidth, "Keep width, use min_size height")
			.value("KeepHeight", PresetResizeMode::KeepHeight, "Keep height, use min_size width")
			.value("KeepSize", PresetResizeMode::KeepSize, "Keep the current size");

		py::enum_<SizeFlags>(m, "SizeFlags", py::arithmetic(),
			"Bit flags for RectTransformComponent.size_flags_horizontal / size_flags_vertical, "
			"controlling how a child is sized inside a container. Combine with |, e.g. "
			"SizeFlags.FILL | SizeFlags.EXPAND (the result is a plain int, which the "
			"size_flags properties accept).")
			.value("SHRINK_BEGIN", SizeShrinkBegin,
				"Keep minimum size and align to the start (left/top) of the slot")
			.value("FILL", SizeFill,
				"Stretch to fill the slot on this axis")
			.value("EXPAND", SizeExpand,
				"Claim a share of leftover space along the container's main axis (see stretch_ratio)")
			.value("SHRINK_CENTER", SizeShrinkCenter,
				"Keep minimum size and center within the slot")
			.value("SHRINK_END", SizeShrinkEnd,
				"Keep minimum size and align to the end (right/bottom) of the slot");

		auto rectClass = py::class_<RectTransformComponent>(m, "RectTransformComponent",
			"Anchor-based 2D layout for UI Objects. The final rect is "
			"anchors (fractions of the parent rect) + pixel offsets, clamped to min_size.")

			.def_property("anchor_min",
				[](RectTransformComponent& self) { return self.anchorMin; },
				[](RectTransformComponent& self, glm::vec2 a) { self.SetAnchors(a, self.anchorMax); },
				"Top-left anchor as a 0-1 fraction of the parent rect")
			.def("set_anchor_min", [](RectTransformComponent& self, glm::vec2 a) {
			self.SetAnchors(a, self.anchorMax);
				}, py::arg("anchor_min"),
					"Set anchor_min. See the anchor_min property.")

			.def_property("anchor_max",
				[](RectTransformComponent& self) { return self.anchorMax; },
				[](RectTransformComponent& self, glm::vec2 a) { self.SetAnchors(self.anchorMin, a); },
				"Bottom-right anchor as a 0-1 fraction of the parent rect")
			.def("set_anchor_max", [](RectTransformComponent& self, glm::vec2 a) {
			self.SetAnchors(self.anchorMin, a);
				}, py::arg("anchor_max"),
					"Set anchor_max. See the anchor_max property.")

			.def("set_anchors", &RectTransformComponent::SetAnchors,
				py::arg("anchor_min"), py::arg("anchor_max"),
				"Set both anchors at once.\n\n"
				"Example:\n"
				"    ```python\n"
				"    rt.set_anchors(Vector2(0, 0), Vector2(1, 1))  # stretch to fill parent\n"
				"    ```")

			.def("get_anchor", &RectTransformComponent::GetAnchor, py::arg("side"),
				"Anchor value for one edge")
			.def("set_anchor", &RectTransformComponent::SetAnchor,
				py::arg("side"), py::arg("value"),
				py::arg("keep_offset") = false, py::arg("push_opposite_anchor") = true,
				"Set one edge's anchor. With keep_offset=False the offsets are recalculated so "
				"the edge stays where it is. If the anchor would cross the opposite one, "
				"push_opposite_anchor=True moves the opposite anchor with it, otherwise the "
				"value stops at the opposite anchor.")

			.def_property("anchor_preset",
				[](RectTransformComponent& self) { return self.anchorPreset; },
				[](RectTransformComponent& self, AnchorPreset p) { self.SetAnchorPreset(p); },
				"Current AnchorPreset. Setting it applies the preset, keeping the current size "
				"with no margin.")
			.def("set_anchor_preset", &RectTransformComponent::SetAnchorPreset, py::arg("preset"),
				"Set anchor_preset. See the anchor_preset property.")
			.def("set_anchors_preset", &RectTransformComponent::SetAnchorsPreset,
				py::arg("preset"), py::arg("keep_offsets") = false,
				"Apply a preset's anchors only. With keep_offsets=False the offsets are "
				"recalculated so the rect stays in place; with True the offset values are left "
				"unchanged, so the rect may move. Custom does nothing.")
			.def("set_anchors_and_offsets_preset", &RectTransformComponent::SetAnchorsAndOffsetsPreset,
				py::arg("preset"), py::arg("mode") = PresetResizeMode::KeepSize, py::arg("margin") = 0.0f,
				"Apply a preset's anchors and reposition the rect to match, inset by margin. "
				"Custom does nothing.\n\n"
				"Example:\n"
				"    ```python\n"
				"    rt.set_anchors_and_offsets_preset(AnchorPreset.BottomRight, margin=16)\n"
				"    ```")
			.def("detect_anchor_preset", &RectTransformComponent::DetectAnchorPreset,
				"The AnchorPreset matching the current anchors, or Custom")

			.def_property("offset_min",
				[](RectTransformComponent& self) { return self.offsetMin; },
				[](RectTransformComponent& self, glm::vec2 o) { self.SetOffsets(o, self.offsetMax); },
				"Pixel offset from the min anchor point")
			.def("set_offset_min", [](RectTransformComponent& self, glm::vec2 o) {
			self.SetOffsets(o, self.offsetMax);
				}, py::arg("offset_min"),
					"Set offset_min. See the offset_min property.")

			.def_property("offset_max",
				[](RectTransformComponent& self) { return self.offsetMax; },
				[](RectTransformComponent& self, glm::vec2 o) { self.SetOffsets(self.offsetMin, o); },
				"Pixel offset from the max anchor point")
			.def("set_offset_max", [](RectTransformComponent& self, glm::vec2 o) {
			self.SetOffsets(self.offsetMin, o);
				}, py::arg("offset_max"),
					"Set offset_max. See the offset_max property.")

			.def("set_offsets", &RectTransformComponent::SetOffsets,
				py::arg("offset_min"), py::arg("offset_max"),
				"Set both offsets at once")

			.def("get_offset", &RectTransformComponent::GetOffset, py::arg("side"),
				"Pixel offset for one edge")
			.def("set_offset", &RectTransformComponent::SetOffset,
				py::arg("side"), py::arg("value"),
				"Set the pixel offset for one edge")

			.def("set_anchored_rect", &RectTransformComponent::SetAnchoredRect,
				py::arg("center"), py::arg("size"),
				"Position the rect by its center and size, as offsets from the anchors. Most "
				"useful when the anchors are a single point (not stretched).\n\n"
				"Example:\n"
				"    ```python\n"
				"    rt.set_anchors(Vector2(0.5, 0.5), Vector2(0.5, 0.5))\n"
				"    rt.set_anchored_rect(Vector2(0, 0), Vector2(200, 50))\n"
				"    ```")

			.def_property("min_size",
				[](RectTransformComponent& self) { return self.minSize; },
				[](RectTransformComponent& self, glm::vec2 s) { self.SetMinSize(s); },
				"Minimum resolved size in pixels. Clamped to >= 0.")
			.def("set_min_size", &RectTransformComponent::SetMinSize, py::arg("min_size"),
				"Set min_size. See the min_size property.")

			.def_property("grow_horizontal",
				[](RectTransformComponent& self) { return self.growH; },
				[](RectTransformComponent& self, GrowDirection g) { self.SetGrowDirection(g, self.growV); },
				"Horizontal GrowDirection used when min_size.x is applied")
			.def("set_grow_horizontal", [](RectTransformComponent& self, GrowDirection g) {
			self.SetGrowDirection(g, self.growV);
				}, py::arg("grow_horizontal"),
					"Set grow_horizontal. See the grow_horizontal property.")

			.def_property("grow_vertical",
				[](RectTransformComponent& self) { return self.growV; },
				[](RectTransformComponent& self, GrowDirection g) { self.SetGrowDirection(self.growH, g); },
				"Vertical GrowDirection used when min_size.y is applied")
			.def("set_grow_vertical", [](RectTransformComponent& self, GrowDirection g) {
			self.SetGrowDirection(self.growH, g);
				}, py::arg("grow_vertical"),
					"Set grow_vertical. See the grow_vertical property.")

			.def("set_grow_direction", &RectTransformComponent::SetGrowDirection,
				py::arg("horizontal"), py::arg("vertical"),
				"Set both grow directions at once")
				.def_property("size_flags_horizontal",
					[](RectTransformComponent& self) { return self.sizeFlagsH; },
					[](RectTransformComponent& self, int f) {
						self.sizeFlagsH = f;
						self.MarkDirty();
					},
					"SizeFlags controlling this rect's horizontal sizing inside a container. "
					"Defaults to SizeFlags.FILL | SizeFlags.EXPAND. Ignored when the parent is not a container.")
			.def("set_size_flags_horizontal", [](RectTransformComponent& self, int f) {
			self.sizeFlagsH = f;
			self.MarkDirty();
				}, py::arg("size_flags_horizontal"),
					"Set size_flags_horizontal. See the size_flags_horizontal property.")

			.def_property("size_flags_vertical",
				[](RectTransformComponent& self) { return self.sizeFlagsV; },
				[](RectTransformComponent& self, int f) {
					self.sizeFlagsV = f;
					self.MarkDirty();
				},
				"SizeFlags controlling this rect's vertical sizing inside a container. "
				"Defaults to SizeFlags.FILL | SizeFlags.EXPAND. Ignored when the parent is not a container.")
			.def("set_size_flags_vertical", [](RectTransformComponent& self, int f) {
			self.sizeFlagsV = f;
			self.MarkDirty();
				}, py::arg("size_flags_vertical"),
					"Set size_flags_vertical. See the size_flags_vertical property.")

			.def_property("stretch_ratio",
				[](RectTransformComponent& self) { return self.stretchRatio; },
				[](RectTransformComponent& self, float r) {
					self.stretchRatio = std::max(r, 0.0f);
					self.MarkDirty();
				},
				"Relative share of leftover space this rect receives along a container's main "
				"axis when SizeFlags.EXPAND is set. Defaults to 1. Clamped to >= 0.")
			.def("set_stretch_ratio", [](RectTransformComponent& self, float r) {
			self.stretchRatio = std::max(r, 0.0f);
			self.MarkDirty();
				}, py::arg("stretch_ratio"),
					"Set stretch_ratio. See the stretch_ratio property.")

			.def_property_readonly("combined_min_size",
				[](RectTransformComponent& self) { return self.GetCombinedMinSize(); },
				"Smallest size this rect needs: the larger of min_size and what its children "
				"(e.g. a container's contents) require")
			.def_property_readonly("is_in_container",
				[](RectTransformComponent& self) { return self.IsInContainer(); },
				"True if this rect's parent is a container that controls its layout, in which "
				"case anchors, offsets and size flags are driven by the container")
			.def_property_readonly("is_stretched",
				[](RectTransformComponent& self) { return self.IsStretched(); },
				"True if anchor_min != anchor_max on at least one axis, i.e. the rect "
				"grows/shrinks with its parent")
			.def_property_readonly("rect_position",
				[](RectTransformComponent& self) { return self.GetRect().pos; },
				"Resolved top-left position of the rect in canvas units. Updated when the "
				"canvas next resolves its layout.")
			.def_property_readonly("rect_size",
				[](RectTransformComponent& self) { return self.GetRect().size; },
				"Resolved size of the rect in canvas units. Updated when the canvas next "
				"resolves its layout.")
			.def_property_readonly("current_size",
				[](RectTransformComponent& self) { return self.GetCurrentSize(); },
				"Size computed now from the anchors, offsets, min_size and the parent's rect")
			.def_property_readonly("parent_rect_position",
				[](RectTransformComponent& self) { return self.GetParentRect().pos; },
				"Top-left position of the parent rect in canvas units")
			.def_property_readonly("parent_rect_size",
				[](RectTransformComponent& self) { return self.GetParentRect().size; },
				"Size of the parent rect in canvas units")
			.def_property_readonly("canvas",
				[](RectTransformComponent& self) -> CanvasComponent* { return self.FindCanvas(); },
				py::return_value_policy::reference,
				"The nearest ancestor CanvasComponent, or None");

		EnableGetComponent<RectTransformComponent>(rectClass);
		EnableHasComponent<RectTransformComponent>(rectClass);
		RegisterComponentGetter<RectTransformComponent>(rectClass);
		EnableGetOwner<RectTransformComponent>(rectClass);
		RegisterComponentRemover<RectTransformComponent>(rectClass);
		RegisterComponentAdder<RectTransformComponent>(rectClass,
			[](Object& obj) { return std::make_unique<RectTransformComponent>(&obj); });
		EnableAddComponent<RectTransformComponent>(rectClass);
		EnableRemoveComponent<RectTransformComponent>(rectClass);
		EnableAddObject<RectTransformComponent>(rectClass);
		EnableAddChild<RectTransformComponent>(rectClass);
		EnableRemoveObject<RectTransformComponent>(rectClass);

		py::enum_<TextComponent::HAlign>(m, "TextHAlign", "Horizontal text alignment")
			.value("Left", TextComponent::HAlign::Left)
			.value("Center", TextComponent::HAlign::Center)
			.value("Right", TextComponent::HAlign::Right);

		py::enum_<TextComponent::VAlign>(m, "TextVAlign", "Vertical text alignment")
			.value("Top", TextComponent::VAlign::Top)
			.value("Middle", TextComponent::VAlign::Middle)
			.value("Bottom", TextComponent::VAlign::Bottom);

		py::enum_<TextComponent::TextMode>(m, "TextMode",
			"How a TextComponent interprets its text")
			.value("Plain", TextComponent::TextMode::Plain,
				"The text is drawn exactly as written; markup tags are shown literally")
			.value("Rich", TextComponent::TextMode::Rich,
				"Inline tags (<b>, <i>, <u>, <s>, <color=...>, <size=...>) style parts of the text");

		auto textClass = py::class_<TextComponent>(m, "TextComponent",
			"Draws a string of text inside this Object's RectTransformComponent. "
			"Adding a TextComponent automatically adds a RectTransformComponent if missing.\n\n"
			"In TextMode.Rich the text may contain inline tags:\n"
			"    <b>bold</b>  <i>italic</i>  <u>underline</u>  <s>strikethrough</s>\n"
			"    <color=#RRGGBB>, <color=#RRGGBBAA> or <color=red> ... </color>\n"
			"    <size=32> ... </size>   (font size in canvas units)\n"
			"Tags can be nested. Use \\< to write a literal '<'. Unrecognised tags are left as plain text.")
			.def_property("enable",
				[](TextComponent& self) { return self.Enabled; },
				[](TextComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active")
			.def("set_enable", &TextComponent::SetEnabled, py::arg("enable"),
				"Set enable. See the enable property.")

			.def_readwrite("text", &TextComponent::text,
				"The string to display. In TextMode.Rich it may contain inline style tags "
				"(see the class docs).\n\n"
				"Example:\n"
				"    ```python\n"
				"    label.text = 'HP: <color=red><b>42</b></color> / 100'\n"
				"    ```")
			.def("set_text", [](TextComponent& self, const std::string& t) { self.text = t; },
				py::arg("text"),
				"Set text. See the text property.")

			.def_property("text_mode",
				[](TextComponent& self) { return self.textMode; },
				[](TextComponent& self, TextComponent::TextMode mode) { self.textMode = mode; },
				"TextMode.Plain draws the text as-is; TextMode.Rich parses inline style tags. "
				"Defaults to Rich.")
			.def("set_text_mode", [](TextComponent& self, TextComponent::TextMode mode) { self.textMode = mode; },
				py::arg("text_mode"),
				"Set text_mode. See the text_mode property.")

			.def_property("color",
				[](TextComponent& self) { return self.color; },
				[](TextComponent& self, glm::vec4 c) { self.color = c; },
				"Base text color (RGBA, 0-1). Parts of the text inside a <color> tag use that "
				"tag's color instead (its alpha is multiplied by this color's alpha).")
			.def("set_color", [](TextComponent& self, glm::vec4 c) { self.color = c; },
				py::arg("color"),
				"Set color. See the color property.")

			.def_property("font_size",
				[](TextComponent& self) { return self.fontSize; },
				[](TextComponent& self, float s) { self.fontSize = std::max(s, 1.0f); },
				"Base font size in canvas units (scaled by the canvas scale factor). Clamped to >= 1.")
			.def("set_font_size", [](TextComponent& self, float s) { self.fontSize = std::max(s, 1.0f); },
				py::arg("font_size"),
				"Set font_size. See the font_size property.")

			.def_property("font_path",
				[](TextComponent& self) { return self.fontPath; },
				[](TextComponent& self, const std::string& path) {
					SetVirtualFontPath(self.fontPath, path, "TextComponent.font_path");
				},
				"res:// path to a .ttf/.otf font, or '' for the default font. Setting a path "
				"that doesn't exist logs an error and leaves the font unchanged.")
			.def("set_font", [](TextComponent& self, const std::string& path) {
			SetVirtualFontPath(self.fontPath, path, "TextComponent.set_font");
				}, py::arg("virtual_path"),
					"Set font_path. Pass '' to use the default font.\n\n"
					"Example:\n"
					"    ```python\n"
					"    label.set_font('res://fonts/pixel.ttf')\n"
					"    ```")

			.def_property("bold_font_path",
				[](TextComponent& self) { return self.boldFontPath; },
				[](TextComponent& self, const std::string& path) {
					SetVirtualFontPath(self.boldFontPath, path, "TextComponent.bold_font_path");
				},
				"res:// path to the font used for <b> text in TextMode.Rich, or '' to fake "
				"bold from the regular font. Setting a path that doesn't exist logs an error "
				"and leaves it unchanged.")
			.def("set_bold_font", [](TextComponent& self, const std::string& path) {
			SetVirtualFontPath(self.boldFontPath, path, "TextComponent.set_bold_font");
				}, py::arg("virtual_path"),
					"Set bold_font_path. Pass '' to fake bold.")

			.def_property("italic_font_path",
				[](TextComponent& self) { return self.italicFontPath; },
				[](TextComponent& self, const std::string& path) {
					SetVirtualFontPath(self.italicFontPath, path, "TextComponent.italic_font_path");
				},
				"res:// path to the font used for <i> text in TextMode.Rich, or '' to fake "
				"italic from the regular font. Setting a path that doesn't exist logs an error "
				"and leaves it unchanged.")
			.def("set_italic_font", [](TextComponent& self, const std::string& path) {
			SetVirtualFontPath(self.italicFontPath, path, "TextComponent.set_italic_font");
				}, py::arg("virtual_path"),
					"Set italic_font_path. Pass '' to fake italic.")

			.def_property("bold_italic_font_path",
				[](TextComponent& self) { return self.boldItalicFontPath; },
				[](TextComponent& self, const std::string& path) {
					SetVirtualFontPath(self.boldItalicFontPath, path, "TextComponent.bold_italic_font_path");
				},
				"res:// path to the font used for text that is both bold and italic in "
				"TextMode.Rich. If empty, the bold or italic font is used with the missing "
				"style faked. Setting a path that doesn't exist logs an error and leaves it unchanged.")
			.def("set_bold_italic_font", [](TextComponent& self, const std::string& path) {
			SetVirtualFontPath(self.boldItalicFontPath, path, "TextComponent.set_bold_italic_font");
				}, py::arg("virtual_path"),
					"Set bold_italic_font_path. Pass '' to fall back to the bold/italic fonts.")

			.def_property("h_align",
				[](TextComponent& self) { return self.hAlign; },
				[](TextComponent& self, TextComponent::HAlign a) { self.hAlign = a; },
				"TextHAlign: Left, Center or Right within the rect")
			.def("set_h_align", [](TextComponent& self, TextComponent::HAlign a) { self.hAlign = a; },
				py::arg("h_align"),
				"Set h_align. See the h_align property.")

			.def_property("v_align",
				[](TextComponent& self) { return self.vAlign; },
				[](TextComponent& self, TextComponent::VAlign a) { self.vAlign = a; },
				"TextVAlign: Top, Middle or Bottom within the rect")
			.def("set_v_align", [](TextComponent& self, TextComponent::VAlign a) { self.vAlign = a; },
				py::arg("v_align"),
				"Set v_align. See the v_align property.")

			.def_readwrite("word_wrap", &TextComponent::wordWrap,
				"Wrap text to the width of the rect")
			.def("set_word_wrap", [](TextComponent& self, bool w) { self.wordWrap = w; },
				py::arg("word_wrap"),
				"Set word_wrap. See the word_wrap property.");

		EnableGetComponent<TextComponent>(textClass);
		EnableHasComponent<TextComponent>(textClass);
		RegisterComponentGetter<TextComponent>(textClass);
		EnableGetOwner<TextComponent>(textClass);
		RegisterComponentRemover<TextComponent>(textClass);
		RegisterComponentAdder<TextComponent>(textClass,
			[](Object& obj) { return std::make_unique<TextComponent>(&obj); });
		EnableAddComponent<TextComponent>(textClass);
		EnableRemoveComponent<TextComponent>(textClass);
		EnableAddObject<TextComponent>(textClass);
		EnableAddChild<TextComponent>(textClass);
		EnableRemoveObject<TextComponent>(textClass);

		py::enum_<PanelComponent::PanelMode>(m, "PanelMode",
			"How a PanelComponent fills its rect")
			.value("Color", PanelComponent::PanelMode::Color,
				"Solid fill using the panel's color")
			.value("Texture", PanelComponent::PanelMode::Texture,
				"Draws the panel's texture, multiplied by its tint");

		auto panelClass = py::class_<PanelComponent>(m, "PanelComponent",
			"A rectangular UI panel drawn inside this Object's RectTransformComponent, filled "
			"with either a solid color or a texture, with optional rounded corners and border. "
			"Adding a PanelComponent automatically adds a RectTransformComponent if missing.")
			.def_property("enable",
				[](PanelComponent& self) { return self.Enabled; },
				[](PanelComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active")
			.def("set_enable", &PanelComponent::SetEnabled, py::arg("enable"),
				"Set enable. See the enable property.")

			.def_property("mode",
				[](PanelComponent& self) { return self.mode; },
				[](PanelComponent& self, PanelComponent::PanelMode mode) { self.mode = mode; },
				"PanelMode.Color fills the panel with color; PanelMode.Texture draws "
				"texture_path multiplied by tint")
			.def("set_mode", [](PanelComponent& self, PanelComponent::PanelMode mode) { self.mode = mode; },
				py::arg("mode"),
				"Set mode. See the mode property.")

			.def_property("color",
				[](PanelComponent& self) { return self.color; },
				[](PanelComponent& self, glm::vec4 c) { self.color = c; },
				"Fill color (RGBA, 0-1) used in PanelMode.Color")
			.def("set_color", [](PanelComponent& self, glm::vec4 c) { self.color = c; },
				py::arg("color"),
				"Set color. See the color property.")

			.def_property("texture_path",
				[](PanelComponent& self) -> std::string {
					if (self.texturePath.empty()) return self.texturePath;
					return FileManager::getInstance().AbsoluteToVirtual(self.texturePath);
				},
				[](PanelComponent& self, const std::string& virtualPath) {
					SetPanelTexturePath(self, virtualPath, "PanelComponent.texture_path");
				},
				"res:// path to the panel's texture, or '' for none. Only drawn in "
				"PanelMode.Texture. Setting a path that doesn't exist logs an error and "
				"leaves the texture unchanged.")
			.def("set_texture", [](PanelComponent& self, const std::string& virtualPath) {
			SetPanelTexturePath(self, virtualPath, "PanelComponent.set_texture");
				}, py::arg("virtual_path"),
					"Set texture_path. Pass '' to clear it. Does not change mode.\n\n"
					"Example:\n"
					"    ```python\n"
					"    panel.set_texture('res://textures/frame.png')\n"
					"    panel.mode = PanelMode.Texture\n"
					"    ```")

			.def_property("tint",
				[](PanelComponent& self) { return self.tint; },
				[](PanelComponent& self, glm::vec4 c) { self.tint = c; },
				"Color (RGBA, 0-1) the texture is multiplied by in PanelMode.Texture. "
				"White (1, 1, 1, 1) leaves the texture unchanged; lower alpha makes it translucent.")
			.def("set_tint", [](PanelComponent& self, glm::vec4 c) { self.tint = c; },
				py::arg("tint"),
				"Set tint. See the tint property.")

			.def_property("corner_radius",
				[](PanelComponent& self) { return self.cornerRadius; },
				[](PanelComponent& self, float r) { self.cornerRadius = std::max(r, 0.0f); },
				"Corner rounding in canvas units, applied to the fill, texture and border. "
				"Clamped to >= 0 (and to half the panel's smaller side when drawn).")
			.def("set_corner_radius", [](PanelComponent& self, float r) { self.cornerRadius = std::max(r, 0.0f); },
				py::arg("corner_radius"),
				"Set corner_radius. See the corner_radius property.")

			.def_property("border_color",
				[](PanelComponent& self) { return self.borderColor; },
				[](PanelComponent& self, glm::vec4 c) { self.borderColor = c; },
				"Border color (RGBA, 0-1). Only visible when border_thickness > 0.")
			.def("set_border_color", [](PanelComponent& self, glm::vec4 c) { self.borderColor = c; },
				py::arg("border_color"),
				"Set border_color. See the border_color property.")

			.def_property("border_thickness",
				[](PanelComponent& self) { return self.borderThickness; },
				[](PanelComponent& self, float t) { self.borderThickness = std::max(t, 0.0f); },
				"Border thickness in canvas units, drawn inside the panel's edge in either "
				"mode. 0 means no border. Clamped to >= 0.")
			.def("set_border_thickness", [](PanelComponent& self, float t) { self.borderThickness = std::max(t, 0.0f); },
				py::arg("border_thickness"),
				"Set border_thickness. See the border_thickness property.");

		EnableGetComponent<PanelComponent>(panelClass);
		EnableHasComponent<PanelComponent>(panelClass);
		RegisterComponentGetter<PanelComponent>(panelClass);
		EnableGetOwner<PanelComponent>(panelClass);
		RegisterComponentRemover<PanelComponent>(panelClass);
		RegisterComponentAdder<PanelComponent>(panelClass,
			[](Object& obj) { return std::make_unique<PanelComponent>(&obj); });
		EnableAddComponent<PanelComponent>(panelClass);
		EnableRemoveComponent<PanelComponent>(panelClass);
		EnableAddObject<PanelComponent>(panelClass);
		EnableAddChild<PanelComponent>(panelClass);
		EnableRemoveObject<PanelComponent>(panelClass);

		py::enum_<ButtonComponent::ButtonMode>(m, "ButtonMode",
			"How a ButtonComponent draws its background")
			.value("Color", ButtonComponent::ButtonMode::Color,
				"Solid fill using normal_color / hover_color / pressed_color / disabled_color")
			.value("Texture", ButtonComponent::ButtonMode::Texture,
				"Texture(s) multiplied by normal_tint / hover_tint / pressed_tint / disabled_tint");

		auto buttonClass = py::class_<ButtonComponent>(m, "ButtonComponent",
			"A clickable UI button drawn inside this Object's RectTransformComponent: a colored "
			"background (with hover / pressed / disabled colors) and a plain text label. "
			"Adding a ButtonComponent automatically adds a RectTransformComponent if missing.\n\n"
			"Buttons only react to the mouse while the game is running.\n\n"
			"Example:\n"
			"    ```python\n"
			"    btn = self.get_component(ButtonComponent)\n"
			"    def on_play():\n"
			"        load_scene('res://levels/level_1.fscene')\n"
			"    self.play_id = btn.add_click_callback(on_play)\n"
			"    ```")
			.def_property("enable",
				[](ButtonComponent& self) { return self.Enabled; },
				[](ButtonComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active. A disabled button is not drawn and fires no events.")
			.def("set_enable", &ButtonComponent::SetEnabled, py::arg("enable"),
				"Set enable. See the enable property.")

			.def_property("interactable",
				[](ButtonComponent& self) { return self.interactable; },
				[](ButtonComponent& self, bool i) { self.interactable = i; },
				"If False the button is drawn with disabled_color and fires no events, "
				"but is still visible. Unlike enable, this keeps the button on screen.")
			.def("set_interactable", [](ButtonComponent& self, bool i) { self.interactable = i; },
				py::arg("interactable"),
				"Set interactable. See the interactable property.")

			.def_property_readonly("is_hovered",
				[](ButtonComponent& self) { return self.IsHovered(); },
				"True while the mouse pointer is over the button")
			.def_property_readonly("is_pressed",
				[](ButtonComponent& self) { return self.IsPressed(); },
				"True from the moment the mouse goes down on the button until it is released")

			.def_readwrite("text", &ButtonComponent::text,
				"The button's label (plain text, no markup)")
			.def("set_text", [](ButtonComponent& self, const std::string& t) { self.text = t; },
				py::arg("text"),
				"Set text. See the text property.")

			.def_property("font_path",
				[](ButtonComponent& self) { return self.fontPath; },
				[](ButtonComponent& self, const std::string& path) {
					SetVirtualFontPath(self.fontPath, path, "ButtonComponent.font_path");
				},
				"res:// path to a .ttf/.otf font, or '' for the default font. Setting a path "
				"that doesn't exist logs an error and leaves the font unchanged.")
			.def("set_font", [](ButtonComponent& self, const std::string& path) {
			SetVirtualFontPath(self.fontPath, path, "ButtonComponent.set_font");
				}, py::arg("virtual_path"),
					"Set font_path. Pass '' to use the default font.")

			.def_property("font_size",
				[](ButtonComponent& self) { return self.fontSize; },
				[](ButtonComponent& self, float s) { self.fontSize = std::max(s, 1.0f); },
				"Label font size in canvas units (scaled by the canvas scale factor). Clamped to >= 1.")
			.def("set_font_size", [](ButtonComponent& self, float s) { self.fontSize = std::max(s, 1.0f); },
				py::arg("font_size"),
				"Set font_size. See the font_size property.")

			.def_property("text_color",
				[](ButtonComponent& self) { return self.textColor; },
				[](ButtonComponent& self, glm::vec4 c) { self.textColor = c; },
				"Label color (RGBA, 0-1). Drawn at half alpha while the button is not interactable.")
			.def("set_text_color", [](ButtonComponent& self, glm::vec4 c) { self.textColor = c; },
				py::arg("text_color"),
				"Set text_color. See the text_color property.")

			.def_property("normal_color",
				[](ButtonComponent& self) { return self.normalColor; },
				[](ButtonComponent& self, glm::vec4 c) { self.normalColor = c; },
				"Background color (RGBA, 0-1) when idle")
			.def("set_normal_color", [](ButtonComponent& self, glm::vec4 c) { self.normalColor = c; },
				py::arg("normal_color"),
				"Set normal_color. See the normal_color property.")

			.def_property("hover_color",
				[](ButtonComponent& self) { return self.hoverColor; },
				[](ButtonComponent& self, glm::vec4 c) { self.hoverColor = c; },
				"Background color (RGBA, 0-1) while the pointer is over the button")
			.def("set_hover_color", [](ButtonComponent& self, glm::vec4 c) { self.hoverColor = c; },
				py::arg("hover_color"),
				"Set hover_color. See the hover_color property.")

			.def_property("pressed_color",
				[](ButtonComponent& self) { return self.pressedColor; },
				[](ButtonComponent& self, glm::vec4 c) { self.pressedColor = c; },
				"Background color (RGBA, 0-1) while the button is held down with the pointer over it")
			.def("set_pressed_color", [](ButtonComponent& self, glm::vec4 c) { self.pressedColor = c; },
				py::arg("pressed_color"),
				"Set pressed_color. See the pressed_color property.")

			.def_property("disabled_color",
				[](ButtonComponent& self) { return self.disabledColor; },
				[](ButtonComponent& self, glm::vec4 c) { self.disabledColor = c; },
				"Background color (RGBA, 0-1) while interactable is False")
			.def("set_disabled_color", [](ButtonComponent& self, glm::vec4 c) { self.disabledColor = c; },
				py::arg("disabled_color"),
				"Set disabled_color. See the disabled_color property.")

			.def_property("mode",
				[](ButtonComponent& self) { return self.mode; },
				[](ButtonComponent& self, ButtonComponent::ButtonMode mode) { self.mode = mode; },
				"ButtonMode.Color draws the state colors; ButtonMode.Texture draws the textures "
				"multiplied by the state tints")
			.def("set_mode", [](ButtonComponent& self, ButtonComponent::ButtonMode mode) { self.mode = mode; },
				py::arg("mode"),
				"Set mode. See the mode property.")

			.def_property("texture_path",
				[](ButtonComponent& self) { return FileManager::getInstance().AbsoluteToVirtual(self.texturePath); },
				[](ButtonComponent& self, const std::string& p) {
					SetTexturePathChecked(self.texturePath, p, "ButtonComponent.texture_path");
				},
				"res:// path to the button's main texture, or '' for none. Used in ButtonMode.Texture, "
				"and as the fallback for any state without its own texture. A path that doesn't "
				"exist logs an error and leaves the texture unchanged.")
			.def("set_texture", [](ButtonComponent& self, const std::string& p) {
					SetTexturePathChecked(self.texturePath, p, "ButtonComponent.set_texture");
				}, py::arg("virtual_path"),
					"Set texture_path. Pass '' to clear it. Does not change mode.\n\n"
					"Example:\n"
					"    ```python\n"
					"    btn.set_texture('res://ui/button.png')\n"
					"    btn.mode = ButtonMode.Texture\n"
					"    ```")

			.def_property("hover_texture_path",
					[](ButtonComponent& self) { return FileManager::getInstance().AbsoluteToVirtual(self.hoverTexturePath); },
					[](ButtonComponent& self, const std::string& p) {
						SetTexturePathChecked(self.hoverTexturePath, p, "ButtonComponent.hover_texture_path");
				},
				"res:// path to the texture shown while hovered, or '' to use texture_path")
			.def("set_hover_texture", [](ButtonComponent& self, const std::string& p) {
					SetTexturePathChecked(self.hoverTexturePath, p, "ButtonComponent.set_hover_texture");
				}, py::arg("virtual_path"),
					"Set hover_texture_path. Pass '' to fall back to texture_path.")

					.def_property("pressed_texture_path",
					[](ButtonComponent& self) { return FileManager::getInstance().AbsoluteToVirtual(self.pressedTexturePath); },
					[](ButtonComponent& self, const std::string& p) {
						SetTexturePathChecked(self.pressedTexturePath, p, "ButtonComponent.pressed_texture_path");
				},
				"res:// path to the texture shown while pressed, or '' to use texture_path")
			.def("set_pressed_texture", [](ButtonComponent& self, const std::string& p) {
					SetTexturePathChecked(self.pressedTexturePath, p, "ButtonComponent.set_pressed_texture");
				}, py::arg("virtual_path"),
					"Set pressed_texture_path. Pass '' to fall back to texture_path.")

					.def_property("disabled_texture_path",
					[](ButtonComponent& self) { return FileManager::getInstance().AbsoluteToVirtual(self.disabledTexturePath); },
					[](ButtonComponent& self, const std::string& p) {
						SetTexturePathChecked(self.disabledTexturePath, p, "ButtonComponent.disabled_texture_path");
				},
				"res:// path to the texture shown while not interactable, or '' to use texture_path")
			.def("set_disabled_texture", [](ButtonComponent& self, const std::string& p) {
					SetTexturePathChecked(self.disabledTexturePath, p, "ButtonComponent.set_disabled_texture");
				}, py::arg("virtual_path"),
					"Set disabled_texture_path. Pass '' to fall back to texture_path.")

			.def_property("normal_tint",
					[](ButtonComponent& self) { return self.normalTint; },
					[](ButtonComponent& self, glm::vec4 c) { self.normalTint = c; },
					"Color (RGBA, 0-1) the texture is multiplied by when idle. White leaves it unchanged.")
			.def("set_normal_tint", [](ButtonComponent& self, glm::vec4 c) { self.normalTint = c; },
					py::arg("normal_tint"), "Set normal_tint. See the normal_tint property.")

			.def_property("hover_tint",
					[](ButtonComponent& self) { return self.hoverTint; },
					[](ButtonComponent& self, glm::vec4 c) { self.hoverTint = c; },
					"Tint (RGBA, 0-1) while hovered. Use white if hover_texture_path is set.")
			.def("set_hover_tint", [](ButtonComponent& self, glm::vec4 c) { self.hoverTint = c; },
					py::arg("hover_tint"), "Set hover_tint. See the hover_tint property.")

			.def_property("pressed_tint",
					[](ButtonComponent& self) { return self.pressedTint; },
					[](ButtonComponent& self, glm::vec4 c) { self.pressedTint = c; },
					"Tint (RGBA, 0-1) while pressed. Use white if pressed_texture_path is set.")
					.def("set_pressed_tint", [](ButtonComponent& self, glm::vec4 c) { self.pressedTint = c; },
					py::arg("pressed_tint"), "Set pressed_tint. See the pressed_tint property.")

			.def_property("disabled_tint",
					[](ButtonComponent& self) { return self.disabledTint; },
					[](ButtonComponent& self, glm::vec4 c) { self.disabledTint = c; },
					"Tint (RGBA, 0-1) while not interactable")
			.def("set_disabled_tint", [](ButtonComponent& self, glm::vec4 c) { self.disabledTint = c; },
					py::arg("disabled_tint"), "Set disabled_tint. See the disabled_tint property.")

			.def_property("corner_radius",
				[](ButtonComponent& self) { return self.cornerRadius; },
				[](ButtonComponent& self, float r) { self.cornerRadius = std::max(r, 0.0f); },
				"Corner rounding in canvas units. Clamped to >= 0 (and to half the button's "
				"smaller side when drawn).")
			.def("set_corner_radius", [](ButtonComponent& self, float r) { self.cornerRadius = std::max(r, 0.0f); },
				py::arg("corner_radius"),
				"Set corner_radius. See the corner_radius property.")

			.def_property("border_color",
				[](ButtonComponent& self) { return self.borderColor; },
				[](ButtonComponent& self, glm::vec4 c) { self.borderColor = c; },
				"Border color (RGBA, 0-1). Only visible when border_thickness > 0.")
			.def("set_border_color", [](ButtonComponent& self, glm::vec4 c) { self.borderColor = c; },
				py::arg("border_color"),
				"Set border_color. See the border_color property.")

			.def_property("border_thickness",
				[](ButtonComponent& self) { return self.borderThickness; },
				[](ButtonComponent& self, float t) { self.borderThickness = std::max(t, 0.0f); },
				"Border thickness in canvas units. 0 means no border. Clamped to >= 0.")
			.def("set_border_thickness", [](ButtonComponent& self, float t) { self.borderThickness = std::max(t, 0.0f); },
				py::arg("border_thickness"),
				"Set border_thickness. See the border_thickness property.")

			.def("click", &ButtonComponent::Click,
				"Fire the click callbacks as if the button had been clicked. Does nothing if "
				"interactable is False.")

			.def("add_click_callback", [](ButtonComponent& self, py::function func) {
			return AddButtonCallback(self, ButtonComponent::ButtonEvent::Click, std::move(func), "button click");
				}, py::arg("callback"),
					"Call callback() when the button is clicked (mouse pressed and released while "
					"over the button). Returns an id usable with remove_callback().\n\n"
					"Example:\n"
					"    ```python\n"
					"    self.click_id = btn.add_click_callback(self.on_clicked)\n"
					"    ```")
			.def("add_press_callback", [](ButtonComponent& self, py::function func) {
			return AddButtonCallback(self, ButtonComponent::ButtonEvent::Press, std::move(func), "button press");
				}, py::arg("callback"),
					"Call callback() when the mouse goes down on the button. Returns an id usable "
					"with remove_callback().")
			.def("add_release_callback", [](ButtonComponent& self, py::function func) {
			return AddButtonCallback(self, ButtonComponent::ButtonEvent::Release, std::move(func), "button release");
				}, py::arg("callback"),
					"Call callback() when the mouse is released after pressing the button, whether "
					"or not the pointer is still over it. Returns an id usable with remove_callback().")
			.def("add_hover_enter_callback", [](ButtonComponent& self, py::function func) {
			return AddButtonCallback(self, ButtonComponent::ButtonEvent::HoverEnter, std::move(func), "button hover enter");
				}, py::arg("callback"),
					"Call callback() when the pointer moves onto the button. Returns an id usable "
					"with remove_callback().")
			.def("add_hover_exit_callback", [](ButtonComponent& self, py::function func) {
			return AddButtonCallback(self, ButtonComponent::ButtonEvent::HoverExit, std::move(func), "button hover exit");
				}, py::arg("callback"),
					"Call callback() when the pointer moves off the button. Returns an id usable "
					"with remove_callback().")

			.def("remove_callback", &ButtonComponent::RemoveCallback, py::arg("id"),
				"Unregister a callback previously registered with any add_*_callback() method")
			.def("clear_callbacks", &ButtonComponent::ClearCallbacks,
				"Unregister every callback on this button, for all events");

		EnableGetComponent<ButtonComponent>(buttonClass);
		EnableHasComponent<ButtonComponent>(buttonClass);
		RegisterComponentGetter<ButtonComponent>(buttonClass);
		EnableGetOwner<ButtonComponent>(buttonClass);
		RegisterComponentRemover<ButtonComponent>(buttonClass);
		RegisterComponentAdder<ButtonComponent>(buttonClass,
			[](Object& obj) { return std::make_unique<ButtonComponent>(&obj); });
		EnableAddComponent<ButtonComponent>(buttonClass);
		EnableRemoveComponent<ButtonComponent>(buttonClass);
		EnableAddObject<ButtonComponent>(buttonClass);
		EnableAddChild<ButtonComponent>(buttonClass);
		EnableRemoveObject<ButtonComponent>(buttonClass);

		py::enum_<BoxContainerComponent::Direction>(m, "BoxDirection",
			"Main axis of a BoxContainerComponent")
			.value("Horizontal", BoxContainerComponent::Direction::Horizontal,
				"Children are laid out left to right (HBox)")
			.value("Vertical", BoxContainerComponent::Direction::Vertical,
				"Children are laid out top to bottom (VBox)");

		py::enum_<BoxContainerComponent::Alignment>(m, "BoxAlignment",
			"How a BoxContainerComponent positions its children along the main axis when "
			"there is leftover space (i.e. no child is expanding)")
			.value("Begin", BoxContainerComponent::Alignment::Begin, "Pack toward the start (left/top)")
			.value("Center", BoxContainerComponent::Alignment::Center, "Center the children")
			.value("End", BoxContainerComponent::Alignment::End, "Pack toward the end (right/bottom)");

		auto boxClass = py::class_<BoxContainerComponent>(m, "BoxContainerComponent",
			"Lays out its child Objects' RectTransformComponents in a single row (HBox) or "
			"column (VBox). Hidden children and children without a RectTransformComponent are "
			"skipped. Per-child behavior is controlled by each child's "
			"RectTransformComponent.size_flags_horizontal / size_flags_vertical and stretch_ratio. "
			"Adding a BoxContainerComponent automatically adds a RectTransformComponent if missing.\n\n"
			"Example:\n"
			"    ```python\n"
			"    box = self.add_component(BoxContainerComponent)\n"
			"    box.direction = BoxDirection.Vertical\n"
			"    box.separation = 8\n"
			"    child_rt = child.get_component(RectTransformComponent)\n"
			"    child_rt.size_flags_horizontal = SizeFlags.FILL\n"
			"    child_rt.size_flags_vertical = SizeFlags.FILL | SizeFlags.EXPAND\n"
			"    child_rt.stretch_ratio = 2.0\n"
			"    ```")
			.def_property("enable",
				[](BoxContainerComponent& self) { return self.Enabled; },
				[](BoxContainerComponent& self, bool enable) {
					self.SetEnabled(enable);
				},
				"Whether this component is active. A disabled box container does not lay out its children.")
			.def("set_enable", [](BoxContainerComponent& self, bool enable) {
			self.SetEnabled(enable);
				}, py::arg("enable"),
					"Set enable. See the enable property.")

			.def_property("direction",
				[](BoxContainerComponent& self) { return self.direction; },
				[](BoxContainerComponent& self, BoxContainerComponent::Direction d) {
					self.direction = d;
				},
				"BoxDirection: Horizontal lays children out left to right, Vertical top to bottom. "
				"Defaults to Horizontal.")
			.def("set_direction", [](BoxContainerComponent& self, BoxContainerComponent::Direction d) {
			self.direction = d;
				}, py::arg("direction"),
					"Set direction. See the direction property.")

			.def_property("alignment",
				[](BoxContainerComponent& self) { return self.alignment; },
				[](BoxContainerComponent& self, BoxContainerComponent::Alignment a) {
					self.alignment = a;
				},
				"BoxAlignment of the children along the main axis. Only has a visible effect "
				"when there is leftover space, i.e. no child has SizeFlags.EXPAND. "
				"Defaults to Begin.")
			.def("set_alignment", [](BoxContainerComponent& self, BoxContainerComponent::Alignment a) {
			self.alignment = a;
				}, py::arg("alignment"),
					"Set alignment. See the alignment property.")

			.def_property("separation",
				[](BoxContainerComponent& self) { return self.separation; },
				[](BoxContainerComponent& self, float s) {
					self.separation = std::max(s, 0.0f);
				},
				"Gap between adjacent children along the main axis, in canvas units. "
				"Clamped to >= 0. Defaults to 4.")
			.def("set_separation", [](BoxContainerComponent& self, float s) {
			self.separation = std::max(s, 0.0f);
				}, py::arg("separation"),
					"Set separation. See the separation property.")

			.def_property_readonly("content_min_size",
				[](BoxContainerComponent& self) { return self.GetContentMinSize(); },
				"Minimum size (Vector2) needed to fit all visible children plus separators");

		EnableGetComponent<BoxContainerComponent>(boxClass);
		EnableHasComponent<BoxContainerComponent>(boxClass);
		RegisterComponentGetter<BoxContainerComponent>(boxClass);
		EnableGetOwner<BoxContainerComponent>(boxClass);
		RegisterComponentRemover<BoxContainerComponent>(boxClass);
		RegisterComponentAdder<BoxContainerComponent>(boxClass,
			[](Object& obj) { return std::make_unique<BoxContainerComponent>(&obj); });
		EnableAddComponent<BoxContainerComponent>(boxClass);
		EnableRemoveComponent<BoxContainerComponent>(boxClass);
		EnableAddObject<BoxContainerComponent>(boxClass);
		EnableAddChild<BoxContainerComponent>(boxClass);
		EnableRemoveObject<BoxContainerComponent>(boxClass);
	}

	void RegisterComponentBindings(py::module_& m) {
		RegisterPhysicsComponentBindings(m);
		RegisterGUIComponentBindings(m);

		auto renderClass = py::class_<RenderComponent>(m, "RenderComponent")
			.def_property("enable",
				[](RenderComponent& self) { return self.Enabled; },
				[](RenderComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active. Disabling hides the object's rendered shape.")

			.def_property("color",
				[](RenderComponent& self) { return self.color; },
				[](RenderComponent& self, glm::vec4 c) {
					self.color = c;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Tint/fill color (RGBA, 0-1) applied to the shape and any texture")

			.def_property("z_index",
				[](RenderComponent& self) { return self.z_index; },
				[](RenderComponent& self, int z) {
					self.z_index = z;
					EngineManager::getInstance().SceneChangeEvent();
				},
				"Draw order relative to other render components. Higher values draw on top.")

			.def_property("shape",
				[](RenderComponent& self) -> Shape { return self.currentShape; },
				[](RenderComponent& self, Shape shape) { self.SetShape(shape); },
				"The shape used to render this object. Accepts a RectangleShape, "
				"CircleShape, or PolygonShape. Equivalent to calling set_shape().")

			.def("set_shape", &RenderComponent::SetShape, py::arg("shape"),
				"Accepts a RectangleShape, CircleShape, or PolygonShape")

			.def("set_texture", [](RenderComponent& self, const std::string& virtualPath) {
			if (virtualPath.empty()) {
				self.SetTexture("");
				return;
			}
			if (!FileManager::getInstance().VirtualPathExists(virtualPath)) {
				Console::AddMessage(Console::MessageType::Error,
					"set_texture: resource not found: " + virtualPath);
				return;
			}
			self.SetTexture(FileManager::getInstance().VirtualToAbsolute(virtualPath).string());
				}, py::arg("virtual_path"),
					"Load a texture from a res:// path (e.g. 'res://textures/wood.png'), or pass '' to clear it")
			.def("set_enable", &RenderComponent::SetEnabled,
				"Set enable. See the enable property.");


		EnableGetComponent<RenderComponent>(renderClass);
		EnableHasComponent<RenderComponent>(renderClass);
		RegisterComponentGetter<RenderComponent>(renderClass);
		EnableGetOwner<RenderComponent>(renderClass);
		RegisterComponentRemover<RenderComponent>(renderClass);
		RegisterComponentAdder<RenderComponent>(renderClass,
			[](Object& obj) {
				return std::make_unique<RenderComponent>(&obj, std::vector<float>{}, obj.shader, "");
			});
		EnableAddComponent<RenderComponent>(renderClass);
		EnableRemoveComponent<RenderComponent>(renderClass);
		EnableAddObject<RenderComponent>(renderClass);
		EnableAddChild<RenderComponent>(renderClass);
		EnableRemoveObject<RenderComponent>(renderClass);

		auto transformClass = py::class_<TransformComponent>(m, "TransformComponent")
			.def_property("world_position",
				[](TransformComponent& self) -> glm::vec3& { return self.worldPosition; },
				[](TransformComponent& self, glm::vec3 pos) { self.UpdateWorldPosition(pos); },
				py::return_value_policy::reference_internal,
				"World-space position of the object")
			.def_property("enable",
				[](TransformComponent& self) {return self.Enabled; },
				[](TransformComponent& self, bool enable) {self.SetEnabled(enable);},
				"Whether this component is active")
			.def_property("rotation_degrees",
				[](TransformComponent& self) {return self.rotation * (180 / std::numbers::pi);},
				[](TransformComponent& self, float angle) {self.Rotate(angle * (std::numbers::pi / 180));},
				"Rotation in degrees. Equivalent to the rotation property converted to/from radians.")
			.def_property("rotation",
				[](TransformComponent& self) { return self.rotation; },
				[](TransformComponent& self, float angle) { self.Rotate(angle); },
				"Rotation in radians")
			.def_property("size",
				[](TransformComponent& self) { return self.size; },
				[](TransformComponent& self, glm::vec3 scale) { self.Scale(scale); },
				"Scale of the object along each axis")
			.def("set_enable", &TransformComponent::SetEnabled,
				"Set enable. See the enable property.")
			.def("set_size", &TransformComponent::Scale,
				"Set size. See the size property.")
			.def("set_rotation", &TransformComponent::Rotate,
				"Set rotation (radians). See the rotation property.")
			.def("set_rotation_degrees", [](TransformComponent& self, float angle) { self.Rotate(angle * (180 / std::numbers::pi)); },
				"Set rotation_degrees. See the rotation_degrees property.")
			.def("update_world_position", &TransformComponent::UpdateWorldPosition,
				"Set world_position. See the world_position property.")
			.def("to_local_coordinates", [](TransformComponent& self, glm::vec3 worldCoordinates) {self.ProjectToWorld(worldCoordinates, true);},
				"Convert a world-space point into this object's local/model space")
			.def("to_world_coordinates", [](TransformComponent& self, glm::vec3 localCoordinates) {self.ProjectToWorld(localCoordinates, false);},
				"Convert a local/model-space point into world space");
		EnableGetComponent<TransformComponent>(transformClass);
		EnableHasComponent<TransformComponent>(transformClass);
		RegisterComponentGetter<TransformComponent>(transformClass);
		EnableGetOwner<TransformComponent>(transformClass);
		EnableAddComponent<TransformComponent>(transformClass);
		EnableRemoveComponent<TransformComponent>(transformClass);
		EnableAddObject<TransformComponent>(transformClass);
		EnableAddChild<TransformComponent>(transformClass);
		EnableRemoveObject<TransformComponent>(transformClass);

		auto collisionClass = py::class_<CollisionComponent>(m, "CollisionComponent")
			.def_property("enable",
				[](CollisionComponent& self) { return self.Enabled; },
				[](CollisionComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active")
			.def("set_enable", &CollisionComponent::SetEnabled,
				"Set enable. See the enable property.")

			.def_property("is_static",
				[](CollisionComponent& self) { return self.isStatic; },
				[](CollisionComponent& self, bool s) { self.isStatic = s; },
				"Whether this object is treated as immovable for collision resolution "
				"(other bodies collide against it, but it is never pushed)")
			.def("set_static", [](CollisionComponent& self, bool s) { self.isStatic = s; },
				py::arg("is_static"),
				"Set is_static. See the is_static property.")

			.def_property("collision_layer",
				[](CollisionComponent& self) { return self.collisionLayer; },
				[](CollisionComponent& self, uint16_t layer) { self.SetCollisionLayer(layer); },
				"CollisionLayer bit flags describing what this object is. Combined with "
				"other objects' collision_mask to decide whether they collide.")
			.def("set_collision_layer", &CollisionComponent::SetCollisionLayer, py::arg("layer"),
				"Set collision_layer. See the collision_layer property.")

			.def_property("collision_mask",
				[](CollisionComponent& self) { return self.collisionMask; },
				[](CollisionComponent& self, uint16_t mask) { self.SetCollisionMask(mask); },
				"CollisionMask bit flags describing which layers this object collides with")
			.def("set_collision_mask", &CollisionComponent::SetCollisionMask, py::arg("mask"),
				"Set collision_mask. See the collision_mask property.")

			.def_property("sync_with_render_component",
				[](CollisionComponent& self) {
					CollisionShapeEntry* res = self.GetResolutionShape();
					if (!res && !self.shapes.empty()) res = &self.shapes.front();
					return res ? res->syncWithRenderComponent : false;
				},
				[](CollisionComponent& self, bool sync) {
					CollisionShapeEntry* res = self.GetResolutionShape();
					if (!res && !self.shapes.empty()) res = &self.shapes.front();
					if (res) self.SetSyncWithRenderComponent(*res, sync);
				},
				"Whether the resolution shape (or the first shape if none is set as resolution) "
				"automatically mirrors this object's RenderComponent shape. When True, calling "
				"set_shape() on that shape will be overridden on the next sync.")
			.def("set_sync_with_render_component", [](CollisionComponent& self, bool sync) {
			CollisionShapeEntry* res = self.GetResolutionShape();
			if (!res && !self.shapes.empty()) res = &self.shapes.front();
			if (res) self.SetSyncWithRenderComponent(*res, sync);
				}, py::arg("sync"),
					"Set sync_with_render_component. See the sync_with_render_component property.")

			.def_property("shape",
				[](CollisionComponent& self) -> Shape { return self.resolutionShape; },
				[](CollisionComponent& self, Shape shape) { self.SetShape(shape); },
				"The resolution shape used for physical collision response. Equivalent to "
				"calling set_shape() with no shape_id.")
			.def("set_shape", [](CollisionComponent& self, Shape shape) {
			CollisionShapeEntry* res = self.GetResolutionShape();
			if (!res && !self.shapes.empty()) res = &self.shapes.front();
			if (res && res->syncWithRenderComponent) {
				Console::PrintWarning("CollisionComponent: set_shape called while sync_with_render_component "
					"is True; shape will be overridden by RenderComponent");
			}
			self.SetShape(shape);
				}, py::arg("shape"),
					"Accepts a RectangleShape, CircleShape, or PolygonShape. Applies to the "
					"resolution shape (or the first shape if none is set as resolution).")
			.def("add_shape", &CollisionComponent::AddShape,
				py::arg("shape"), py::arg("name") = "",
				"Add a new collision shape to this component. Returns its shape_id.\n\n"
				"Example:\n"
				"    ```python\n"
				"    sid = col.add_shape(CircleShape(Vector3(0,0,0), 1.0), 'Detector')\n"
				"    ```")

			.def("remove_shape", &CollisionComponent::RemoveShape, py::arg("shape_id"),
				"Remove a collision shape by id, as returned by add_shape()")

			.def("get_shape_ids", [](CollisionComponent& self) {
			std::vector<int> ids;
			ids.reserve(self.shapes.size());
			for (auto& e : self.shapes) ids.push_back(e.id);
			return ids;
				}, "Returns the ids of every collision shape on this component")

			.def("get_shape_name", [](CollisionComponent& self, int shapeId) {
			CollisionShapeEntry* e = self.GetShape(shapeId);
			if (!e) throw py::value_error("get_shape_name: invalid shape_id");
			return e->name;
				}, py::arg("shape_id"),
					"Get the display name of the shape with the given id")

			.def("set_shape_name", [](CollisionComponent& self, int shapeId, std::string name) {
			CollisionShapeEntry* e = self.GetShape(shapeId);
			if (!e) throw py::value_error("set_shape_name: invalid shape_id");
			e->name = name;
				}, py::arg("shape_id"), py::arg("name"),
					"Rename the shape with the given id")

			.def("get_shape", [](CollisionComponent& self, int shapeId) -> Shape {
			CollisionShapeEntry* e = self.GetShape(shapeId);
			if (!e) throw py::value_error("get_shape: invalid shape_id");
			return e->currentShape;
				}, py::arg("shape_id"),
					"Get the Shape object for the shape with the given id")

			.def("get_shape_id", &CollisionComponent::GetShapeId, py::arg("name"),
				"Look up a shape's id by its name (as set in the inspector or via "
				"set_shape_name). Returns -1 if no shape has that name.\n\n"
				"Example:\n"
				"    ```python\n"
				"    detector_id = self.cc.get_shape_id('Aggro Radius')\n"
				"    ```")

			.def("set_shape", [](CollisionComponent& self, int shapeId, Shape shape) {
			CollisionShapeEntry* e = self.GetShape(shapeId);
			if (!e) throw py::value_error("set_shape: invalid shape_id");
			if (e->syncWithRenderComponent) {
				Console::PrintWarning("CollisionComponent: set_shape called while sync_with_render_component "
					"is True for this shape; it will be overridden by RenderComponent");
			}
			self.SetShape(*e, shape);
				}, py::arg("shape_id"), py::arg("shape"),
					"Replace the shape stored under the given shape_id")

			.def("get_sync_with_render_component", [](CollisionComponent& self, int shapeId) {
			CollisionShapeEntry* e = self.GetShape(shapeId);
			if (!e) throw py::value_error("get_sync_with_render_component: invalid shape_id");
			return e->syncWithRenderComponent;
				}, py::arg("shape_id"),
					"Whether the shape with the given id mirrors the RenderComponent shape")

			.def("set_sync_with_render_component", [](CollisionComponent& self, int shapeId, bool sync) {
			CollisionShapeEntry* e = self.GetShape(shapeId);
			if (!e) throw py::value_error("set_sync_with_render_component: invalid shape_id");
			self.SetSyncWithRenderComponent(*e, sync);
				}, py::arg("shape_id"), py::arg("sync"),
					"Set whether the shape with the given id mirrors the RenderComponent shape")

			.def("get_shape_center", [](CollisionComponent& self, int shapeId) {
			CollisionShapeEntry* e = self.GetShape(shapeId);
			if (!e) throw py::value_error("get_shape_center: invalid shape_id");
			return self.GetCenter(*e);
				}, py::arg("shape_id"),
					"World-space center of the shape with the given id")

			.def("get_shape_area", [](CollisionComponent& self, int shapeId) {
			CollisionShapeEntry* e = self.GetShape(shapeId);
			if (!e) throw py::value_error("get_shape_area: invalid shape_id");
			return self.GetArea(*e);
				}, py::arg("shape_id"),
					"Area of the shape with the given id, in world units squared")

			.def_property("resolution_shape_id",
				[](CollisionComponent& self) { return self.resolutionShapeID; },
				[](CollisionComponent& self, int shapeId) { self.SetResolutionShapeID(shapeId); },
				"Id of the shape used for physical collision resolution. -1 means None: "
				"shapes stay collidable for detection, but nothing is physically resolved.")
			.def("set_resolution_shape_id", &CollisionComponent::SetResolutionShapeID, py::arg("shape_id"),
				"Pass -1 for None: shapes stay collidable for detection, but nothing is "
				"physically resolved.")
			.def("get_resolution_shape_id", [](CollisionComponent& self) { return self.resolutionShapeID; },
				"Get resolution_shape_id. See the resolution_shape_id property.")

			.def("is_grounded", &CollisionComponent::isGrounded, py::arg("probe_length") = 0.15f,
				"Cast a short ray straight down from the lowest point of this shape to check for ground")

			.def("add_collision_callback", [](CollisionComponent& self, py::function func) {
			return self.AddCollisionCallback([func](const CollisionEventData& data) {
				py::gil_scoped_acquire gil;
				try { func(data); }
				catch (const py::error_already_set& e) {
					Console::AddMessage(Console::MessageType::Error,
						std::string("collision callback error: ") + e.what());
				}
				});
				}, py::arg("callback"),
					"Fires every physics substep while two shapes are overlapping"
					". Returns an id usable with remove_collision_callback().")
			.def("remove_collision_callback", &CollisionComponent::RemoveCollisionCallback, py::arg("id"),
				"Unregister a callback previously registered with add_collision_callback()")

			.def("add_collision_enter_callback", [](CollisionComponent& self, py::function func) {
			return self.AddCollisionEnterCallback([func](const CollisionEventData& data) {
				py::gil_scoped_acquire gil;
				try { func(data); }
				catch (const py::error_already_set& e) {
					Console::AddMessage(Console::MessageType::Error,
						std::string("collision enter callback error: ") + e.what());
				}
				});
				}, py::arg("callback"), "Fires once on the frame a collision first begins.")
			.def("remove_collision_enter_callback", &CollisionComponent::RemoveCollisionEnterCallback, py::arg("id"),
				"Unregister a callback previously registered with add_collision_enter_callback()")

			.def("add_collision_exit_callback", [](CollisionComponent& self, py::function func) {
			return self.AddCollisionExitCallback([func](const CollisionEventData& data) {
				py::gil_scoped_acquire gil;
				try { func(data); }
				catch (const py::error_already_set& e) {
					Console::AddMessage(Console::MessageType::Error,
						std::string("collision exit callback error: ") + e.what());
				}
				});
				}, py::arg("callback"), "Fires once on the frame a collision stops.")
			.def("remove_collision_exit_callback", &CollisionComponent::RemoveCollisionExitCallback, py::arg("id"),
				"Unregister a callback previously registered with add_collision_exit_callback()");
		EnableGetComponent<CollisionComponent>(collisionClass);
		EnableHasComponent<CollisionComponent>(collisionClass);
		RegisterComponentGetter<CollisionComponent>(collisionClass);
		EnableGetOwner<CollisionComponent>(collisionClass);
		RegisterComponentRemover<CollisionComponent>(collisionClass);
		RegisterComponentAdder<CollisionComponent>(collisionClass,
			[](Object& obj) {
				return std::make_unique<CollisionComponent>(&obj);
			});
		EnableAddComponent<CollisionComponent>(collisionClass);
		EnableRemoveComponent<CollisionComponent>(collisionClass);
		EnableAddObject<CollisionComponent>(collisionClass);
		EnableAddChild<CollisionComponent>(collisionClass);
		EnableRemoveObject<CollisionComponent>(collisionClass);

		auto cameraClass = py::class_<CameraComponent>(m, "CameraComponent")
			.def_property("enable",
				[](CameraComponent& self) { return self.Enabled; },
				[](CameraComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active")
			.def("set_enable", &CameraComponent::SetEnabled, py::arg("enable"),
				"Set enable. See the enable property.")

			.def_property("range",
				[](CameraComponent& self) { return self.GetRange(); },
				[](CameraComponent& self, float r) { self.SetRange(r); },
				"Visible extent (view size/zoom) of the camera")
			.def("get_range", &CameraComponent::GetRange,
				"Get range. See the range property.")
			.def("set_range", &CameraComponent::SetRange, py::arg("range"),
				"Set range. See the range property.")

			.def_property("is_main",
				[](CameraComponent& self) { return Camera::getInstance().mainCam == &self; },
				[](CameraComponent& self, bool isMain) {
					Camera::getInstance().mainCam = isMain ? &self : nullptr;
				},
				"Whether this is the active/main camera. Setting this to True on one camera "
				"does not automatically unset another camera's is_main.")
			.def("set_is_main", [](CameraComponent& self, bool isMain) {
			Camera::getInstance().mainCam = isMain ? &self : nullptr;
				}, py::arg("is_main"),
					"Set is_main. See the is_main property.");

		EnableGetComponent<CameraComponent>(cameraClass);
		EnableHasComponent<CameraComponent>(cameraClass);
		RegisterComponentGetter<CameraComponent>(cameraClass);
		EnableGetOwner<CameraComponent>(cameraClass);
		RegisterComponentRemover<CameraComponent>(cameraClass);
		RegisterComponentAdder<CameraComponent>(cameraClass,
			[](Object& obj) {
				return std::make_unique<CameraComponent>(&obj);
			});
		EnableAddComponent<CameraComponent>(cameraClass);
		EnableRemoveComponent<CameraComponent>(cameraClass);
		EnableAddObject<CameraComponent>(cameraClass);
		EnableAddChild<CameraComponent>(cameraClass);
		EnableRemoveObject<CameraComponent>(cameraClass);

		auto audioClass = py::class_<AudioComponent>(m, "AudioComponent")
			.def_property("enable",
				[](AudioComponent& self) { return self.Enabled; },
				[](AudioComponent& self, bool enable) { self.SetEnabled(enable); },
				"Whether this component is active. Disabling unloads every track's sound.")
			.def("set_enable", &AudioComponent::SetEnabled, py::arg("enable"),
				"Set enable. See the enable property.")

			.def_property("listener",
				[](AudioComponent& self) { return self.listener; },
				[](AudioComponent& self, bool listener) {
					self.listener = listener;
					if (listener) {
						AudioManager::getInstance().activeListener = &self;
						for (auto& obj : ObjectManager::getInstance().allObjects) {
							auto* audioComp = obj->GetComponent<AudioComponent>();
							if (audioComp && audioComp != &self && audioComp->listener) {
								audioComp->listener = false;
							}
						}
					}
					else if (AudioManager::getInstance().activeListener == &self) {
						AudioManager::getInstance().activeListener = nullptr;
					}
				},
				"Whether this component is the scene's active audio listener. Setting this to "
				"True unsets listener on any other AudioComponent in the scene.")
			.def("set_listener", [](AudioComponent& self, bool listener) {
			self.listener = listener;
			if (listener) {
				AudioManager::getInstance().activeListener = &self;
				for (auto& obj : ObjectManager::getInstance().allObjects) {
					auto* audioComp = obj->GetComponent<AudioComponent>();
					if (audioComp && audioComp != &self && audioComp->listener) {
						audioComp->listener = false;
					}
				}
			}
			else if (AudioManager::getInstance().activeListener == &self) {
				AudioManager::getInstance().activeListener = nullptr;
			}
				}, py::arg("listener"),
					"Set listener. See the listener property.")

			.def("get_track_names", [](AudioComponent& self) {
			std::vector<std::string> names;
			names.reserve(self.audioEntries.size());
			for (auto& e : self.audioEntries) names.push_back(e.name);
			return names;
				}, "Names of every audio track on this component")

			.def("add_track", [](AudioComponent& self, std::string name, const std::string& path,
				bool streaming, bool loop, float volume) {
					self.AddAudioTrack(name, path, streaming, loop, volume);
					return self.audioEntries.back().name;
				}, py::arg("name") = "", py::arg("path") = "", py::arg("streaming") = false,
					py::arg("loop") = false, py::arg("volume") = 1.0f,
					"Add a new audio track and return its actual name. If name collides with an "
					"existing track, a numeric suffix is appended to keep it unique, so check the "
					"returned value rather than assuming it matches what you passed in.\n\n"
					"Example:\n"
					"    ```python\n"
					"    track = audio.add_track('Footstep', 'res://sfx/step.wav')\n"
					"    audio.play(track)\n"
					"    ```")

			.def("remove_track", &AudioComponent::RemoveAudioTrack, py::arg("name"),
				"Remove the track with the given name")

			.def("get_audio_path", [](AudioComponent& self, const std::string& name) -> std::string {
			AudioEntry* e = self.FindAudioEntry(name);
			if (!e) throw py::value_error("get_audio_path: no track named '" + name + "'");
			if (e->audioPath.empty()) return e->audioPath;
			return FileManager::getInstance().AbsoluteToVirtual(e->audioPath);
				}, py::arg("name"),
					"res:// path to the track's audio file")

			.def("set_audio_path", [](AudioComponent& self, const std::string& name, const std::string& virtualPath) {
			if (!self.FindAudioEntry(name)) {
				throw py::value_error("set_audio_path: no track named '" + name + "'");
			}
			if (virtualPath.empty()) {
				self.SetAudioPath(name, "");
				return;
			}
			if (!FileManager::getInstance().VirtualPathExists(virtualPath)) {
				Console::AddMessage(Console::MessageType::Error,
					"AudioComponent.set_audio_path: resource not found: " + virtualPath);
				return;
			}
			self.SetAudioPath(name, FileManager::getInstance().VirtualToAbsolute(virtualPath).string());
				}, py::arg("name"), py::arg("path"),
					"Set the audio file (a res:// path) for the given track. (Re)loads the sound "
					"immediately using its current streaming/loop settings.")

			.def("get_streaming", [](AudioComponent& self, const std::string& name) {
			AudioEntry* e = self.FindAudioEntry(name);
			if (!e) throw py::value_error("get_streaming: no track named '" + name + "'");
			return e->streaming;
				}, py::arg("name"),
					"Whether the given track streams from disk rather than being fully decoded into memory")
			.def("set_streaming", &AudioComponent::SetStreaming, py::arg("name"), py::arg("streaming"),
				"Set streaming for the given track. Reloads the sound if a path is set.")

			.def("get_loop", [](AudioComponent& self, const std::string& name) {
			AudioEntry* e = self.FindAudioEntry(name);
			if (!e) throw py::value_error("get_loop: no track named '" + name + "'");
			return e->loop;
				}, py::arg("name"),
					"Whether the given track loops when it reaches the end")
			.def("set_loop", &AudioComponent::SetLooping, py::arg("name"), py::arg("loop"),
				"Set loop for the given track. Reloads the sound if a path is set.")

			.def("get_volume", [](AudioComponent& self, const std::string& name) {
			AudioEntry* e = self.FindAudioEntry(name);
			if (!e) throw py::value_error("get_volume: no track named '" + name + "'");
			return e->volume;
				}, py::arg("name"),
					"Playback volume of the given track")
			.def("set_volume", &AudioComponent::SetVolume, py::arg("name"), py::arg("volume"),
				"Set volume for the given track. Only takes effect once the track's sound is loaded.")

			.def("get_is_playing", [](AudioComponent& self, const std::string& name) {
			AudioEntry* e = self.FindAudioEntry(name);
			if (!e) throw py::value_error("get_is_playing: no track named '" + name + "'");
			return e->isPlaying;
				}, py::arg("name"),
					"Whether the given track is currently playing")

			.def("play", &AudioComponent::PlayAudioTrack, py::arg("name"),
				"Start (or resume) playback of the track with the given name.\n\n"
				"Example:\n"
				"    ```python\n"
				"    audio.play('Footstep')\n"
				"    ```")
			.def("pause", &AudioComponent::PauseAudioTrack, py::arg("name"),
				"Pause playback of the track with the given name")
			.def("stop", &AudioComponent::StopAudioTrack, py::arg("name"),
				"Stop playback of the track with the given name");

		EnableGetComponent<AudioComponent>(audioClass);
		EnableHasComponent<AudioComponent>(audioClass);
		RegisterComponentGetter<AudioComponent>(audioClass);
		EnableGetOwner<AudioComponent>(audioClass);
		RegisterComponentRemover<AudioComponent>(audioClass);
		RegisterComponentAdder<AudioComponent>(audioClass,
			[](Object& obj) {
				return std::make_unique<AudioComponent>(&obj);
			});
		EnableAddComponent<AudioComponent>(audioClass);
		EnableRemoveComponent<AudioComponent>(audioClass);
		EnableAddObject<AudioComponent>(audioClass);
		EnableAddChild<AudioComponent>(audioClass);
		EnableRemoveObject<AudioComponent>(audioClass);
	}

	Object* CreateDefaultObject() {
		Object* obj = new Object(Shader("Resources/Shaders/vertex.txt", "Resources/Shaders/fragment.txt"));

		obj->AddComponent(std::make_unique<EditorRenderComponent>(obj, obj->shader, "Resources/Images/Object.png", 0.075f));
		obj->AddComponent(std::make_unique<TransformComponent>(obj, obj->shader,
			obj->GetComponent<EditorRenderComponent>()->GetCenter()));
		obj->AddComponent(std::make_unique<MouseInteractComponent>(obj));

		return obj;
	}

	void RegisterSceneBindings(py::module_& m) {
		m.def("load_scene", [](const std::string& virtualPath) {
			SceneManager::getInstance().RequestLoadScene(virtualPath);
			}, py::arg("path"),
				"Load a scene from a res:// path, replacing the current live scene.\n\n"
				"Example:\n"
				"    ```python\n"
				"    load_scene('res://levels/level_2.fscene')\n"
				"    ```");

		m.def("add_scene", [](const std::string& path, Object* parent) -> Object* {
			if (path.rfind("res://", 0) != 0) {
				throw py::value_error("add_scene: path must be a res:// path, got '" + path + "'");
			}

			std::vector<Object*> newObjects;
			Object* root = SceneManager::getInstance().AddScene(path, parent, newObjects);
			if (!root) {
				throw py::value_error("add_scene: failed to load scene '" + path + "'");
			}

			ScriptManager::getInstance().RunScriptsLoad(newObjects);
			ScriptManager::getInstance().RunScriptsStart(newObjects);

			return root;
			}, py::arg("path"), py::arg("parent") = nullptr, py::return_value_policy::reference,
				"Load a scene from a res:// path and add it as a child of parent (or as a "
				"root-level object if parent is None). Returns the newly created root Object "
				"of the loaded scene.\n\n"
				"Example:\n"
				"    ```python\n"
				"    enemy = add_scene('res://enemy.fscene', self.owner)\n"
				"    enemy.get_component(TransformComponent).world_position = spawn_point\n"
				"    ```");
	}

	void RegisterObjectBindings(py::module_& m) {
		py::class_<Object, std::unique_ptr<Object, py::nodelete>>(m, "Object")
			.def(py::init(&CreateDefaultObject),
				"Creates a new Object, not yet part of the scene — call "
				"add_object() to insert it.")
			.def_readwrite("name", &Object::name,
				"Display name of this Object")
			.def_readwrite("hidden", &Object::hidden,
				"Whether this Object is hidden. Prefer show()/hide() over setting this directly.")
			.def_property_readonly("id", [](Object& self) { return self.id; },
				"Unique id of this Object")
			.def_property_readonly("parent", [](Object& self) -> Object* {
			return self.parent;
				}, py::return_value_policy::reference,
				"This Object's parent, or None if it has none")
			.def_property_readonly("parent_id", [](Object& self) { return self.parentID; },
				"Id of this Object's parent, or an invalid id if it has none")
			.def_property_readonly("children", [](Object& self) {
			return self.children;
				}, py::return_value_policy::reference,
				"This Object's direct children")

			.def("set_name", [](Object& self, const std::string& name) { self.name = name; },
				py::arg("name"),
				"Set name. See the name property.")
			.def("show", &Object::Show,
				"Unhide this Object")
			.def("hide", &Object::Hide,
				"Hide this Object")
			.def("get_parent", [](Object& self) -> Object* {
			return self.parent;
				}, py::return_value_policy::reference,
				"Get parent. See the parent property.")
			.def("get_parent_id", [](Object& self) { return self.parentID; },
				"Get parent_id. See the parent_id property.")
			.def("get_children", [](Object& self) {
			return self.children;
				}, py::return_value_policy::reference,
				"Get children. See the children property.")
			.def("get_children_count", [](Object& self) { return self.children.size(); },
				"Number of direct children this Object has")
			.def("get_component", [](Object& self, py::object componentClass) {
			return GetComponentByPythonType(&self, componentClass);
				}, py::arg("component_class"),
					"Look up a component on this Object")
			.def("add_component", &AddComponentToObject, py::arg("component"),
				"Attach a component instance to this Object.\n\n"
				"Example:\n"
				"    ```python\n"
				"    obj.add_component(RenderComponent)\n"
				"    ```")
			.def("has_component", &HasComponentOnObject, py::arg("component"),
				"Check if this Object has a component of the given type.\n\n"
				"Example:\n"
				"    ```python\n"
				"    obj.has_component(RenderComponent)\n"
				"    ```")
			.def("remove_component", &RemoveComponentFromObject, py::arg("component_class"),
				"Remove a component of the given type from this Object.\n\n"
				"Example:\n"
				"    ```python\n"
				"    obj.remove_component(RenderComponent)\n"
				"    ```")
			.def("add_object", [](Object&, Object* obj, Object* parent) {
			return AddObjectToScene(obj, parent);
				}, py::arg("obj"), py::arg("parent") = nullptr,
					py::return_value_policy::reference,
					"Add a newly created Object to the scene, optionally parented to another Object")
			.def("add_child", [](Object& self, Object* obj) {
			return AddObjectToScene(obj, &self);
				}, py::arg("obj"),
					py::return_value_policy::reference,
					"Add obj as a child of this Object")
			.def("remove_object", [](Object&, Object* obj) {
			RemoveObjectFromScene(obj);
				}, py::arg("obj"),
					"Remove an object from the scene");

		m.def("get_all_objects", []() {
			std::vector<Object*> result;
			result.reserve(ObjectManager::getInstance().allObjects.size());
			for (auto& obj : ObjectManager::getInstance().allObjects) {
				result.push_back(obj.get());
			}
			return result;
			}, py::return_value_policy::reference,
			"Every Object currently in the scene. Useful for linear searches instead of "
				"maintaining your own registry.\n\n"
				"Example:\n"
				"    ```python\n"
				"    enemies = [o for o in get_all_objects() if o.has_component(Enemy)]\n"
				"    ```");

		m.def("find_objects_with_component", [](py::object componentClass) {
			std::vector<Object*> result;
			for (auto& obj : ObjectManager::getInstance().allObjects) {
				if (HasComponentOnObject(obj.get(), componentClass)) {
					result.push_back(obj.get());
				}
			}
			return result;
			}, py::arg("component_class"), py::return_value_policy::reference,
				"Every Object in the scene that has the given component type.\n\n"
				"Example:\n"
				"    ```python\n"
				"    enemies = find_objects_with_component(Enemy)\n"
				"    ```");

		py::class_<PointMass>(m, "PointMass",
			"A single mass point within a SoftBodyComponent's mass-spring aggregate.")
			.def_property_readonly("index", [](PointMass& self) { return self.index; },
				"Index of this point mass within its SoftBodyComponent.mass_aggregate")
			.def_property_readonly("is_center", [](PointMass& self) { return self.isCenter; },
				"Whether this is the soft body's center point mass")

			.def_property_readonly("soft_body", [](PointMass& self) -> SoftBodyComponent* {
			return self.sb;
				}, py::return_value_policy::reference,
				"The SoftBodyComponent this point mass belongs to")

			.def_property("point_radius",
				[](PointMass& self) { return self.pointRadius; },
				[](PointMass& self, float r) { self.pointRadius = r; },
				"Collision radius of this individual point mass")
			.def("set_point_radius", [](PointMass& self, float r) { self.pointRadius = r; },
				py::arg("point_radius"),
				"Set point_radius. See the point_radius property.")

			.def_property_readonly("local_pos", [](PointMass& self) { return self.localPos; },
				"Rest position in the parent object's local/model space")

			.def_property("world_pos",
				[](PointMass& self) { return self.worldPos; },
				[](PointMass& self, glm::vec3 pos) { self.UpdateWorldPosition(pos); },
				"Current world-space position of this point mass. Setting this teleports "
				"it immediately, bypassing springs — same as update_world_position().")
			.def("get_world_position", &PointMass::GetWorldPosition,
				"Get world_pos. See the world_pos property.")
			.def("update_world_position", &PointMass::UpdateWorldPosition, py::arg("position"),
				"Move this point mass to a new world position immediately (bypasses springs)")

			.def_property("velocity",
				[](PointMass& self) { return self.velocity; },
				[](PointMass& self, glm::vec3 v) { self.velocity = v; },
				"Linear velocity of this individual point mass")
			.def("set_velocity", [](PointMass& self, glm::vec3 v) { self.velocity = v; },
				py::arg("velocity"),
				"Set velocity. See the velocity property.")

			.def_property_readonly("acceleration", [](PointMass& self) {
			return PhysicsEngine::PS().gravity + self.acceleration;
				},
				"Total acceleration this frame (gravity/base + accumulated forces)")

			.def_property("mass",
				[](PointMass& self) { return 1.0f / self.inverseMass; },
				[](PointMass& self, float mass) { if (mass > 0.0f) self.inverseMass = 1.0f / mass; },
				"Mass of this individual point mass. Values <= 0 are ignored.")
			.def("set_mass", [](PointMass& self, float mass) {
			if (mass > 0.0f) self.inverseMass = 1.0f / mass;
				}, py::arg("mass"),
					"Set mass. See the mass property.")

			.def_property("inverse_mass",
				[](PointMass& self) { return self.inverseMass; },
				[](PointMass& self, float invMass) { self.inverseMass = invMass; },
				"1/mass of this individual point mass. Set to 0 to pin it in place.")
			.def("set_inverse_mass", [](PointMass& self, float invMass) { self.inverseMass = invMass; },
				py::arg("inverse_mass"),
				"Set inverse_mass. See the inverse_mass property.")

			.def("__repr__", [](PointMass& self) {
			std::ostringstream ss;
			ss << "PointMass(index=" << self.index << ", is_center=" << (self.isCenter ? "True" : "False") << ")";
			return ss.str();
				});

		py::class_<FluidParticle>(m, "FluidParticle",
			"A single SPH particle owned by a FluidComponent.")
			.def_property_readonly("owner", [](FluidParticle& self) -> Object* {
			return self.parent;
				}, py::return_value_policy::reference,
				"The Object whose FluidComponent owns this particle")

			.def_property("position",
				[](FluidParticle& self) { return self.position; },
				[](FluidParticle& self, glm::vec3 pos) {
					self.position = pos;
					self.predictedPosition = pos;
				},
				"World-space position of this particle. Setting this also resets "
				"predicted_position, teleporting the particle immediately.")
			.def("set_position", [](FluidParticle& self, glm::vec3 pos) {
			self.position = pos;
			self.predictedPosition = pos;
				}, py::arg("position"),
					"Set position. See the position property.")

			.def_property_readonly("predicted_position",
				[](FluidParticle& self) { return self.predictedPosition; },
				"Position predicted by the solver this substep (read-only)")

			.def_property("velocity",
				[](FluidParticle& self) { return self.velocity; },
				[](FluidParticle& self, glm::vec3 v) { self.velocity = v; },
				"Linear velocity of this particle")
			.def("set_velocity", [](FluidParticle& self, glm::vec3 v) { self.velocity = v; },
				py::arg("velocity"),
				"Set velocity. See the velocity property.")

			.def_property("collision_radius",
				[](FluidParticle& self) { return self.collisionRadius; },
				[](FluidParticle& self, float r) { self.collisionRadius = r; },
				"Physical collision radius of this individual particle")
			.def("set_collision_radius", [](FluidParticle& self, float r) { self.collisionRadius = r; },
				py::arg("collision_radius"),
				"Set collision_radius. See the collision_radius property.")

			.def_property("mass",
				[](FluidParticle& self) { return self.mass; },
				[](FluidParticle& self, float mass) {
					if (mass <= 0.0f) mass = 0.001f;
					self.mass = mass;
					self.invMass = 1.0f / mass;
				},
				"Mass of this individual particle. Values <= 0 are clamped to 0.001.")
			.def("set_mass", [](FluidParticle& self, float mass) {
			if (mass <= 0.0f) mass = 0.001f;
			self.mass = mass;
			self.invMass = 1.0f / mass;
				}, py::arg("mass"),
					"Set mass. See the mass property.")

			.def_property("inverse_mass",
				[](FluidParticle& self) { return self.invMass; },
				[](FluidParticle& self, float invMass) {
					self.invMass = invMass;
					self.mass = invMass > 0.0f ? 1.0f / invMass : 0.0f;
				},
				"1/mass of this individual particle")
			.def("set_inverse_mass", [](FluidParticle& self, float invMass) {
			self.invMass = invMass;
			self.mass = invMass > 0.0f ? 1.0f / invMass : 0.0f;
				}, py::arg("inverse_mass"),
					"Set inverse_mass. See the inverse_mass property.")

			.def_property("rest_density",
				[](FluidParticle& self) { return self.restDensity; },
				[](FluidParticle& self, float d) { self.restDensity = d; },
				"Target density for this individual particle, overriding FluidComponent.rest_density")
			.def("set_rest_density", [](FluidParticle& self, float d) { self.restDensity = d; },
				py::arg("rest_density"),
				"Set rest_density. See the rest_density property.")

			.def_property_readonly("density", [](FluidParticle& self) { return self.density; },
				"Density computed by the solver this substep (read-only)")

			.def_property("viscosity",
				[](FluidParticle& self) { return self.viscosity; },
				[](FluidParticle& self, float v) { self.viscosity = v; },
				"Viscosity for this individual particle, overriding FluidComponent.viscosity")
			.def("set_viscosity", [](FluidParticle& self, float v) { self.viscosity = v; },
				py::arg("viscosity"),
				"Set viscosity. See the viscosity property.")

			.def_property("smoothing_radius",
				[](FluidParticle& self) { return self.smoothingRadius; },
				[](FluidParticle& self, float r) {
					self.smoothingRadius = r;
					self.poly6Coeff = PhysicsEngine::getInstance().Poly6Coefficient(r);
					self.spikyCoeff = PhysicsEngine::getInstance().SpikyCoefficient(r);
				},
				"SPH smoothing radius for this individual particle, overriding FluidComponent.smoothing_radius")
			.def("set_smoothing_radius", [](FluidParticle& self, float r) {
			self.smoothingRadius = r;
			self.poly6Coeff = PhysicsEngine::getInstance().Poly6Coefficient(r);
			self.spikyCoeff = PhysicsEngine::getInstance().SpikyCoefficient(r);
				}, py::arg("smoothing_radius"),
					"Set smoothing_radius. See the smoothing_radius property.")

			.def_property("epsilon",
				[](FluidParticle& self) { return self.epsilon; },
				[](FluidParticle& self, float e) { self.epsilon = e; },
				"Relaxation parameter (CFM) for this individual particle, overriding FluidComponent.epsilon")
			.def("set_epsilon", [](FluidParticle& self, float e) { self.epsilon = e; }, py::arg("epsilon"),
				"Set epsilon. See the epsilon property.")

			.def_property("vorticity_strength",
				[](FluidParticle& self) { return self.vorticityEps; },
				[](FluidParticle& self, float v) { self.vorticityEps = v; },
				"Vorticity confinement strength for this individual particle, overriding "
				"FluidComponent.vorticity_strength")
			.def("set_vorticity_strength", [](FluidParticle& self, float v) { self.vorticityEps = v; },
				py::arg("vorticity_strength"),
				"Set vorticity_strength. See the vorticity_strength property.")

			.def_property_readonly("lambda", [](FluidParticle& self) { return self.lambda; },
				"Constraint multiplier from the solver's last substep (read-only)")

			.def("__repr__", [](FluidParticle& self) {
			std::ostringstream ss;
			ss << "FluidParticle(position=(" << self.position.x << ", "
				<< self.position.y << ", " << self.position.z << "))";
			return ss.str();
				});
		py::class_<GasParticle>(m, "GasParticle",
			"A single SPH particle owned by a GasComponent.")
			.def_property_readonly("owner", [](GasParticle& self) -> Object* {
			return self.parent;
				}, py::return_value_policy::reference,
				"The Object whose GasComponent owns this particle")

			.def_property("position",
				[](GasParticle& self) { return self.position; },
				[](GasParticle& self, glm::vec3 pos) {
					self.position = pos;
					self.predictedPosition = pos;
				},
				"World-space position of this particle. Setting this also resets "
				"predicted_position, teleporting the particle immediately.")
			.def("set_position", [](GasParticle& self, glm::vec3 pos) {
			self.position = pos;
			self.predictedPosition = pos;
				}, py::arg("position"),
					"Set position. See the position property.")

			.def_property_readonly("predicted_position",
				[](GasParticle& self) { return self.predictedPosition; },
				"Position predicted by the solver this substep (read-only)")

			.def_property("velocity",
				[](GasParticle& self) { return self.velocity; },
				[](GasParticle& self, glm::vec3 v) { self.velocity = v; },
				"Linear velocity of this particle")
			.def("set_velocity", [](GasParticle& self, glm::vec3 v) { self.velocity = v; },
				py::arg("velocity"),
				"Set velocity. See the velocity property.")

			.def_property("collision_radius",
				[](GasParticle& self) { return self.collisionRadius; },
				[](GasParticle& self, float r) { self.collisionRadius = r; },
				"Physical collision radius of this individual particle")
			.def("set_collision_radius", [](GasParticle& self, float r) { self.collisionRadius = r; },
				py::arg("collision_radius"),
				"Set collision_radius. See the collision_radius property.")

			.def_property("mass",
				[](GasParticle& self) { return self.mass; },
				[](GasParticle& self, float mass) {
					if (mass <= 0.0f) mass = 0.001f;
					self.mass = mass;
					self.invMass = 1.0f / mass;
				},
				"Mass of this individual particle. Values <= 0 are clamped to 0.001.")
			.def("set_mass", [](GasParticle& self, float mass) {
			if (mass <= 0.0f) mass = 0.001f;
			self.mass = mass;
			self.invMass = 1.0f / mass;
				}, py::arg("mass"),
					"Set mass. See the mass property.")

			.def_property("inverse_mass",
				[](GasParticle& self) { return self.invMass; },
				[](GasParticle& self, float invMass) {
					self.invMass = invMass;
					self.mass = invMass > 0.0f ? 1.0f / invMass : 0.0f;
				},
				"1/mass of this individual particle")
			.def("set_inverse_mass", [](GasParticle& self, float invMass) {
			self.invMass = invMass;
			self.mass = invMass > 0.0f ? 1.0f / invMass : 0.0f;
				}, py::arg("inverse_mass"),
					"Set inverse_mass. See the inverse_mass property.")

			.def_property("rest_density",
				[](GasParticle& self) { return self.restDensity; },
				[](GasParticle& self, float d) { self.restDensity = d; },
				"Target ambient density for this individual particle, overriding GasComponent.rest_density")
			.def("set_rest_density", [](GasParticle& self, float d) { self.restDensity = d; },
				py::arg("rest_density"),
				"Set rest_density. See the rest_density property.")

			.def_property_readonly("density", [](GasParticle& self) { return self.density; },
				"Density computed by the solver this substep (read-only)")

			.def_property("viscosity",
				[](GasParticle& self) { return self.viscosity; },
				[](GasParticle& self, float v) { self.viscosity = v; },
				"Viscosity for this individual particle, overriding GasComponent.viscosity")
			.def("set_viscosity", [](GasParticle& self, float v) { self.viscosity = v; },
				py::arg("viscosity"),
				"Set viscosity. See the viscosity property.")

			.def_property("stiffness",
				[](GasParticle& self) { return self.stiffness; },
				[](GasParticle& self, float s) { self.stiffness = s; },
				"Equation-of-state stiffness for this individual particle, overriding GasComponent.stiffness")
			.def("set_stiffness", [](GasParticle& self, float s) { self.stiffness = s; },
				py::arg("stiffness"),
				"Set stiffness. See the stiffness property.")

			.def_property("gamma",
				[](GasParticle& self) { return self.gamma; },
				[](GasParticle& self, float g) { self.gamma = g; },
				"Polytropic exponent for this individual particle, overriding GasComponent.gamma")
			.def("set_gamma", [](GasParticle& self, float g) { self.gamma = g; },
				py::arg("gamma"),
				"Set gamma. See the gamma property.")

			.def_property("temperature",
				[](GasParticle& self) { return self.temperature; },
				[](GasParticle& self, float t) { self.temperature = t; },
				"Current temperature of this individual particle")
			.def("set_temperature", [](GasParticle& self, float t) { self.temperature = t; },
				py::arg("temperature"),
				"Set temperature. See the temperature property.")

			.def_property("ambient_temperature",
				[](GasParticle& self) { return self.ambientTemperature; },
				[](GasParticle& self, float t) { self.ambientTemperature = t; },
				"Temperature this particle cools/warms toward, overriding GasComponent.ambient_temperature")
			.def("set_ambient_temperature", [](GasParticle& self, float t) { self.ambientTemperature = t; },
				py::arg("ambient_temperature"),
				"Set ambient_temperature. See the ambient_temperature property.")

			.def_property("thermal_diffusivity",
				[](GasParticle& self) { return self.thermalDiffusivity; },
				[](GasParticle& self, float d) { self.thermalDiffusivity = d; },
				"Heat diffusion rate for this individual particle, overriding GasComponent.thermal_diffusivity")
			.def("set_thermal_diffusivity", [](GasParticle& self, float d) { self.thermalDiffusivity = d; },
				py::arg("thermal_diffusivity"),
				"Set thermal_diffusivity. See the thermal_diffusivity property.")

			.def_property("cooling_rate",
				[](GasParticle& self) { return self.coolingRate; },
				[](GasParticle& self, float r) { self.coolingRate = r; },
				"Cooling rate for this individual particle, overriding GasComponent.cooling_rate")
				.def_property("compliance",
					[](GasParticle& self) { return self.compliance; },
					[](GasParticle& self, float c) { self.compliance = c; },
					"Constraint compliance (inverse stiffness) for this individual particle")
				.def("set_compliance", [](GasParticle& self, float c) { self.compliance = c; },
					py::arg("compliance"),
					"Set compliance. See the compliance property.")

				.def_property("can_dissipate",
					[](GasParticle& self) { return self.canDissipate; },
					[](GasParticle& self, bool c) { self.canDissipate = c; },
					"Whether this individual particle shrinks and fades over time, overriding "
					"GasComponent.can_dissipate")
				.def("set_can_dissipate", [](GasParticle& self, bool c) { self.canDissipate = c; },
					py::arg("can_dissipate"),
					"Set can_dissipate. See the can_dissipate property.")

				.def_property("radius_scale",
					[](GasParticle& self) { return self.radiusScale; },
					[](GasParticle& self, float s) { self.radiusScale = s; },
					"Current size multiplier (1 = full size). Decays toward 0 while dissipating; "
					"the particle is removed once it drops below GasComponent.min_radius.")
				.def("set_radius_scale", [](GasParticle& self, float s) { self.radiusScale = s; },
					py::arg("radius_scale"),
					"Set radius_scale. See the radius_scale property.")

				.def_property("drift_dir",
					[](GasParticle& self) { return self.driftDir; },
					[](GasParticle& self, glm::vec3 d) { self.driftDir = d; },
					"Direction this particle drifts in while dissipating (unit vector, randomized on seed)")
				.def("set_drift_dir", [](GasParticle& self, glm::vec3 d) { self.driftDir = d; },
					py::arg("drift_dir"),
					"Set drift_dir. See the drift_dir property.")

				.def_property("has_split",
					[](GasParticle& self) { return self.hasSplit; },
					[](GasParticle& self, bool s) { self.hasSplit = s; },
					"Whether this particle has already spawned its dissipation wisps. "
					"Set to True to prevent it from splitting.")
				.def("set_has_split", [](GasParticle& self, bool s) { self.hasSplit = s; },
					py::arg("has_split"),
					"Set has_split. See the has_split property.")

				.def_property_readonly("dissipation_generation",
					[](GasParticle& self) { return self.dissipationGeneration; },
					"How many wisp splits deep this particle is (0 = original particle)")

				.def_property_readonly("is_visual_only",
					[](GasParticle& self) { return self.isVisualOnly; },
					"True for wisps spawned by dissipation: they are rendered and drift, but "
					"aren't part of the physics solver")
			.def("set_cooling_rate", [](GasParticle& self, float r) { self.coolingRate = r; },
				py::arg("cooling_rate"),
				"Set cooling_rate. See the cooling_rate property.")

			.def_property("smoothing_radius",
				[](GasParticle& self) { return self.smoothingRadius; },
				[](GasParticle& self, float r) {
					self.smoothingRadius = r;
					self.poly6Coeff = PhysicsEngine::getInstance().Poly6Coefficient(r);
					self.spikyCoeff = PhysicsEngine::getInstance().SpikyCoefficient(r);
				},
				"SPH smoothing radius for this individual particle, overriding GasComponent.smoothing_radius")
			.def("set_smoothing_radius", [](GasParticle& self, float r) {
			self.smoothingRadius = r;
			self.poly6Coeff = PhysicsEngine::getInstance().Poly6Coefficient(r);
			self.spikyCoeff = PhysicsEngine::getInstance().SpikyCoefficient(r);
				}, py::arg("smoothing_radius"),
					"Set smoothing_radius. See the smoothing_radius property.")

			.def_property("epsilon",
				[](GasParticle& self) { return self.epsilon; },
				[](GasParticle& self, float e) { self.epsilon = e; },
				"Relaxation parameter (CFM) for this individual particle, overriding GasComponent.epsilon")
			.def("set_epsilon", [](GasParticle& self, float e) { self.epsilon = e; }, py::arg("epsilon"),
				"Set epsilon. See the epsilon property.")

			.def_property("vorticity_strength",
				[](GasParticle& self) { return self.vorticityEps; },
				[](GasParticle& self, float v) { self.vorticityEps = v; },
				"Vorticity confinement strength for this individual particle, overriding "
				"GasComponent.vorticity_strength")
			.def("set_vorticity_strength", [](GasParticle& self, float v) { self.vorticityEps = v; },
				py::arg("vorticity_strength"),
				"Set vorticity_strength. See the vorticity_strength property.")

			.def_property_readonly("lambda", [](GasParticle& self) { return self.lambda; },
				"Constraint multiplier from the solver's last substep (read-only)")

			.def("__repr__", [](GasParticle& self) {
			std::ostringstream ss;
			ss << "GasParticle(position=(" << self.position.x << ", "
				<< self.position.y << ", " << self.position.z << "), temperature="
				<< self.temperature << ")";
			return ss.str();
				});
	}

	std::vector<AgentComponent*> FindAllAgents() {
		std::vector<AgentComponent*> result;
		for (auto& obj : ObjectManager::getInstance().allObjects) {
			if (auto* agent = obj->GetComponent<AgentComponent>()) {
				if (agent->Enabled) result.push_back(agent);
			}
		}
		std::sort(result.begin(), result.end(), [](AgentComponent* a, AgentComponent* b) {
			return a->AgentId() < b->AgentId();
			});
		return result;
	}

	constexpr const char* kFusionModelRunnerSource = R"PYCODE(
import os
import fusion
import gymnasium as gym
from stable_baselines3 import PPO, SAC, A2C, DDPG, TD3
from stable_baselines3.common.vec_env import DummyVecEnv
import numpy as np

_model_cache = {}

is_training = False


def _resolve_algo_class(algorithm):
    algos = {"PPO": PPO, "SAC": SAC, "A2C": A2C, "DDPG": DDPG, "TD3": TD3}
    if algorithm not in algos:
        raise ValueError(f"fusion_model_runner: unknown algorithm '{algorithm}'")
    return algos[algorithm]


def _resolve_existing_path(abs_path):
    """Returns the actual file path that exists on disk (path or path + '.zip'), or None."""
    if os.path.exists(abs_path):
        return abs_path
    if os.path.exists(abs_path + ".zip"):
        return abs_path + ".zip"
    return None


class _SpaceOnlyEnv(gym.Env):
    """Placeholder env exposing only the spaces set_venv() needs to attach to — never reset
    or stepped, just used to construct a matching DummyVecEnv for the restored wrapper."""
    def __init__(self, observation_space, action_space):
        super().__init__()
        self.observation_space = observation_space
        self.action_space = action_space

    def reset(self, *, seed=None, options=None):
        return self.observation_space.sample(), {}

    def step(self, action):
        return self.observation_space.sample(), 0.0, False, False, {}


class _LoadedModel:
    __slots__ = ("model", "vecnorm", "mtime")

    def __init__(self, model, vecnorm, mtime):
        self.model = model
        self.vecnorm = vecnorm
        self.mtime = mtime


def _try_load_vecnormalize(existing_model_path, model, display_path):
    try:
        from fusion_gym import _extract_vecnormalize
        restored = _extract_vecnormalize(existing_model_path)
    except Exception as e:
        fusion.Console.PrintError(
            f"fusion_model_runner: failed to read bundled normalization stats for "
            f"'{display_path}' ({e}); predicting with raw observations, which may reduce accuracy.")
        return None

    if restored is None:
        return None

    dummy_env = DummyVecEnv([lambda: _SpaceOnlyEnv(model.observation_space, model.action_space)])
    restored.set_venv(dummy_env)
    restored.training = False     # never update stats from live gameplay observations
    restored.norm_reward = False  # reward normalization is meaningless at inference time
    return restored


def load_model(path, algorithm="PPO"):
    if not path:
        return None

    abs_path = fusion.File.virtual_to_absolute(path)

    existing_path = _resolve_existing_path(abs_path)
    if existing_path is None:
        fusion.Console.PrintError(f"fusion_model_runner: model file not found: {path}")
        return None

    current_mtime = os.path.getmtime(existing_path)

    key = (abs_path, algorithm)
    cached = _model_cache.get(key)
    if cached is not None and cached.mtime == current_mtime:
        return cached
    if cached is not None:
        fusion.Console.Print(f"fusion_model_runner: model file changed, reloading: {path}")

    try:
        algo_cls = _resolve_algo_class(algorithm)
        model = algo_cls.load(existing_path)
    except Exception as e:
        fusion.Console.PrintError(f"fusion_model_runner: failed to load model '{path}': {e}")
        return None

    vecnorm = _try_load_vecnormalize(existing_path, model, path)

    loaded = _LoadedModel(model, vecnorm, current_mtime)
    _model_cache[key] = loaded
    return loaded


def predict(loaded, observation, deterministic=True):
    if loaded is None:
        return None
    try:
        obs = np.array(observation, dtype=np.float32)
        if loaded.vecnorm is not None:
            obs = loaded.vecnorm.normalize_obs(obs)
        action, _ = loaded.model.predict(obs, deterministic=deterministic)
        if isinstance(action, np.ndarray):
            return action.tolist()
        return action.item() if hasattr(action, "item") else action
    except Exception as e:
        fusion.Console.PrintError(f"fusion_model_runner: prediction failed: {e}")
        return None


def clear_cache():
    _model_cache.clear()
)PYCODE";

	void RegisterEnvironmentBindings(py::module_& rlModule) {
		py::module_ envMod = rlModule.def_submodule("Environment", "Headless RL stepping API");
		envMod.def("get_action_space", []() -> py::object {
			auto agents = FindAllAgents();
			if (agents.empty())
				throw py::value_error("Environment.get_action_space: no AgentComponent in the scene");
			py::object space = agents.front()->GetActionSpace();
			if (space.is_none()) {
				throw py::value_error(
					"Environment.get_action_space: no action space configured. Call "
					"agent.set_action_space(<a gymnasium.spaces.Space>) from the attached "
					"script's OnStart before training.\n\n"
					"Example:\n"
					"    ```python\n"
					"    from gymnasium import spaces\n"
					"    self.agent.set_action_space(spaces.MultiDiscrete([3, 2, 2]))\n"
					"    ```");
			}
			return space;
			}, "Returns the gymnasium.spaces.Space configured via AgentComponent.set_action_space() "
			"on the scene's first AgentComponent, ordered by agent_id. All agents must share the "
				"same action space configuration.");

		envMod.def("get_observation_space", []() -> py::object {
			auto agents = FindAllAgents();
			if (agents.empty())
				throw py::value_error("Environment.get_observation_space: no AgentComponent in the scene");
			return agents.front()->GetObservationSpace();
			}, "Returns the gymnasium.spaces.Space configured via AgentComponent.set_observation_space() "
			"on the scene's first AgentComponent, or None if unset (in which case a default Box "
				"inferred from observation length is used).");

		envMod.def("get_snapshot", [](int width, int height) -> py::array_t<uint8_t> {
			if (width <= 0 || height <= 0)
				throw py::value_error("Environment.get_snapshot: width and height must be positive");

			std::vector<unsigned char> pixels;
			{
				py::gil_scoped_release release;
				EngineManager::getInstance().RunOnMainThread([&pixels, width, height]() {
					pixels = Renderer::getInstance().CaptureSnapshot(width, height);
					});
			}

			py::array_t<uint8_t> result({ height, width, 3 });
			std::memcpy(result.mutable_data(), pixels.data(), pixels.size());
			return result;
			}, py::arg("width") = 128, py::arg("height") = 128,
				"Render the scene off-screen (works even during headless training) and return it as "
				"an (height, width, 3) uint8 RGB array.\n\n"
				"Example:\n"
				"    ```python\n"
				"    frame = fusionRL.Environment.get_snapshot(84, 84)\n"
				"    self.agent.add_observation((frame.astype('float32') / 255.0).flatten().tolist())\n"
				"    ```");

		envMod.def("get_num_agents", []() {
			return (int)FindAllAgents().size();
			}, "Number of active AgentComponents in the scene. When >1, every agent shares "
			"the single policy passed to train() (self-play).");

		envMod.def("step", [](py::list actions) {
			EngineManager& eng = EngineManager::getInstance();

			{
				py::gil_scoped_release release;
				std::lock_guard<std::mutex> lock(eng.headlessSimMutex);
				py::gil_scoped_acquire gil;
				auto agents = FindAllAgents();
				if (agents.empty())
					throw py::value_error("Environment.step: no AgentComponent in the scene");
				if (agents.size() != actions.size())
					throw py::value_error("Environment.step: got " + std::to_string(actions.size()) +
						" actions for " + std::to_string(agents.size()) + " agents");
				for (size_t i = 0; i < agents.size(); i++) agents[i]->SetAction(actions[i]);
			}

			const float PHYSICS_STEP = 1.0f / 60.0f;

			if (eng.liveTrainingRenderActive.load()) {
				py::gil_scoped_release release;
				eng.RunOnMainThread([PHYSICS_STEP]() {
					std::lock_guard<std::mutex> lock(EngineManager::getInstance().headlessSimMutex);

					PhysicsEngine::getInstance().ProcessPhysics(PHYSICS_STEP);
					SceneManager::getInstance().ProcessPendingSceneLoad();

					bool wasHeadless = EngineManager::getInstance().isHeadless;
					EngineManager::getInstance().isHeadless = false;

					ScriptManager::getInstance().Update();
					Camera::getInstance().ProcessCamera(PHYSICS_STEP);

					Viewport* gameViewport = EditorManager::getInstance().gameViewport;
					gameViewport->BeginRenderGame();
					Renderer::getInstance().EnsureAllRenderResourcesLoaded();
					glm::vec4& bg = EngineManager::getInstance().EngineSettings.backgroundColor;
					glClearColor(bg.r, bg.g, bg.b, bg.a);
					glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
					Renderer::getInstance().Draw();
					gameViewport->EndRenderGame();

					EngineManager::getInstance().isHeadless = wasHeadless;
					});
			}
			else {
				py::gil_scoped_release release;
				std::lock_guard<std::mutex> lock(eng.headlessSimMutex);
				PhysicsEngine::getInstance().ProcessPhysics(PHYSICS_STEP);
				SceneManager::getInstance().ProcessPendingSceneLoad();
				ScriptManager::getInstance().Update();
			}

			py::list obsList, rewardList, doneList;
			{
				py::gil_scoped_release release;
				std::lock_guard<std::mutex> lock(eng.headlessSimMutex);
				py::gil_scoped_acquire gil;
				for (auto* agent : FindAllAgents()) {
					py::list obs;
					for (float v : agent->GetObservation()) obs.append(v);
					obsList.append(obs);
					rewardList.append(agent->ConsumeReward());
					doneList.append(agent->ConsumeDone());
				}
			}
			return py::make_tuple(obsList, rewardList, doneList);
			}, py::arg("actions"),
				"Advance the simulation by one physics tick. actions must have one entry per "
				"AgentComponent in the scene (ordered by agent_id). Returns (obs_list, "
				"reward_list, done_list), one entry per agent.");

		envMod.def("reset", []() -> py::list {
			{
				py::gil_scoped_release release;
				EngineManager::getInstance().RunOnMainThread([]() {
					const std::string& sceneToLoad = HeadlessMonitor::getInstance().trainingScenePath;
					sceneToLoad.empty() ? SceneManager::getInstance().NewScene()
						: SceneManager::getInstance().LoadSceneFromFile(sceneToLoad);
					SceneManager::getInstance().ProcessPendingSceneLoad();
					ScriptManager::getInstance().RunAllScriptsLoad();
					ScriptManager::getInstance().RunAllScriptsStart();

					auto agents = FindAllAgents();
					if (!agents.empty()) {
						py::gil_scoped_acquire gil;
						py::object space = agents.front()->GetActionSpace();
						if (!space.is_none())
							for (auto* agent : agents) agent->SetAction(space.attr("sample")());
						PhysicsEngine::getInstance().ProcessPhysics(0.0f);
					}
					});
			}

			auto agents = FindAllAgents();
			if (agents.empty())
				throw py::value_error("Environment.reset: no AgentComponent found in the scene.");

			py::list obsList;
			for (auto* agent : agents) {
				agent->ConsumeReward();
				agent->ConsumeDone();
				py::list obs;
				for (float v : agent->GetObservation()) obs.append(v);
				obsList.append(obs);
			}
			return obsList;
			}, "Reload the training scene and return a list of initial observations, one per agent.");

		py::dict envDict = envMod.attr("__dict__");
		py::object builtins = py::module_::import("builtins");
		py::object codeObj = builtins.attr("compile")(
			kFusionModelRunnerSource, "<embedded fusion.Environment model runner>", "exec");
		builtins.attr("exec")(codeObj, envDict);
	}

	void ResetDynamicComponentRegistriesImpl() {
		ComponentRegistry().clear();
		ComponentRemoverRegistry().clear();
		ComponentAdderRegistry().clear();
	}

	void InstallPackageImportHook(py::module_& m) {
		static bool installed = false;
		if (installed) return;
		installed = true;

		m.def("_pack_has_module", [](const std::string& name) {
			return ExportPackageReader::getInstance().HasModule(name);
			});
		m.def("_pack_is_package", [](const std::string& name) {
			return ExportPackageReader::getInstance().IsPackage(name);
			});
		m.def("_pack_get_source", [](const std::string& name) -> py::object {
			if (!ExportPackageReader::getInstance().HasModule(name)) return py::none();
			return py::cast(ExportPackageReader::getInstance().GetSource(name));
			});

		py::dict ns;
		ns["fusion"] = m;

		py::exec(R"(
import sys
import importlib.abc
import importlib.util

class _FusionPackLoader(importlib.abc.Loader):
    def __init__(self, name, is_pkg):
        self._name = name
        self._is_pkg = is_pkg

    def create_module(self, spec):
        return None

    def exec_module(self, module):
        if self._is_pkg and not fusion._pack_has_module(self._name):
            return  # namespace package with no __init__ code — nothing to run
        source = fusion._pack_get_source(self._name)
        if source is None:
            raise ImportError("No packaged source for " + self._name)
        filename = "res://" + self._name.replace(".", "/") + ".py"
        module.__file__ = filename
        code = compile(source, filename, "exec")
        exec(code, module.__dict__)

class _FusionPackFinder(importlib.abc.MetaPathFinder):
    def find_spec(self, fullname, path, target=None):
        has_module = fusion._pack_has_module(fullname)
        is_pkg = fusion._pack_is_package(fullname)
        if not has_module and not is_pkg:
            return None
        return importlib.util.spec_from_loader(fullname, _FusionPackLoader(fullname, is_pkg), is_package=is_pkg)

if not any(type(f).__name__ == "_FusionPackFinder" for f in sys.meta_path):
    sys.meta_path.insert(0, _FusionPackFinder())
)", ns);
	}

	constexpr const char* kFusionGymSource = R"PYCODE(
import os
import io
import zipfile
import pickle
import numpy as np
import gymnasium as gym
from gymnasium import spaces
from stable_baselines3.common.vec_env import VecEnv
import fusion
import fusionRL

_VECNORM_ZIP_ENTRY = "fusion_vecnormalize.pkl"


class FusionEnv(gym.Env):
    """Single-agent adapter over the (always per-agent-list-shaped) native step/reset
    API. Wraps the action into a one-element list and unwraps the single agent's
    entry from the returned lists, so this still matches gym.Env's flat interface."""
    def __init__(self, obs_size: int | None = None):
        super().__init__()

        self.action_space = fusionRL.Environment.get_action_space()

        custom_obs_space = fusionRL.Environment.get_observation_space()
        initial_obs_list = fusionRL.Environment.reset()
        initial_obs = initial_obs_list[0]

        if custom_obs_space is not None:
            self.observation_space = custom_obs_space
        else:
            obs_len = obs_size or len(initial_obs)
            if obs_len == 0:
                raise ValueError(
                    "FusionEnv: the agent's observation is empty. Call "
                    "agent.add_observation(...) from the attached script's Process "
                    "before training."
                )
            self.observation_space = spaces.Box(low=-np.inf, high=np.inf, shape=(obs_len,), dtype=np.float32)

        self._last_obs = np.array(initial_obs, dtype=np.float32)

    def reset(self, *, seed=None, options=None):
        super().reset(seed=seed)
        obs_list = fusionRL.Environment.reset()
        self._last_obs = np.array(obs_list[0], dtype=np.float32)
        return self._last_obs, {}

    def step(self, action):
        obs_list, reward_list, done_list = fusionRL.Environment.step([action])
        self._last_obs = np.array(obs_list[0], dtype=np.float32)
        return self._last_obs, float(reward_list[0]), bool(done_list[0]), False, {}


class FusionMultiAgentVecEnv(VecEnv):
    """Every AgentComponent in the scene is one row of this VecEnv, but the shared
    scene is stepped exactly once per step_wait(). All rows feed the same policy —
    that's what makes this self-play with a single output model. Episodes are
    round-based: when ANY agent's done fires, the whole scene resets and every row
    reports done=True that step, since the agents can't be reset independently."""

    def __init__(self):
        n = fusionRL.Environment.get_num_agents()
        if n < 1:
            raise ValueError("FusionMultiAgentVecEnv: no AgentComponent in the scene")

        self.action_space = fusionRL.Environment.get_action_space()
        custom_obs_space = fusionRL.Environment.get_observation_space()
        initial_obs = fusionRL.Environment.reset()

        if custom_obs_space is not None:
            observation_space = custom_obs_space
        else:
            obs_len = len(initial_obs[0])
            if obs_len == 0:
                raise ValueError(
                    "FusionMultiAgentVecEnv: agent observation is empty. Call "
                    "agent.add_observation(...) before training.")
            observation_space = spaces.Box(low=-np.inf, high=np.inf, shape=(obs_len,), dtype=np.float32)

        super().__init__(n, observation_space, self.action_space)
        self._last_obs = np.array(initial_obs, dtype=np.float32)
        self._actions = None
        self._ep_rewards = np.zeros(n, dtype=np.float64)
        self._ep_lengths = np.zeros(n, dtype=np.int64)

    def reset(self):
        obs = fusionRL.Environment.reset()
        self._last_obs = np.array(obs, dtype=np.float32)
        self._ep_rewards[:] = 0.0
        self._ep_lengths[:] = 0
        return self._last_obs

    def step_async(self, actions):
        self._actions = [
            a.item() if hasattr(a, "item") and a.ndim == 0 else
            (a.tolist() if isinstance(a, np.ndarray) else a)
            for a in actions
        ]

    def step_wait(self):
        obs, rewards, dones = fusionRL.Environment.step(self._actions)
        obs = np.array(obs, dtype=np.float32)
        rewards = np.array(rewards, dtype=np.float64)
        dones = np.array(dones, dtype=bool)

        self._ep_rewards += rewards
        self._ep_lengths += 1

        infos = [{} for _ in range(self.num_envs)]
        if dones.any():
            for i in range(self.num_envs):
                infos[i]["episode"] = {"r": float(self._ep_rewards[i]), "l": int(self._ep_lengths[i])}
                infos[i]["terminal_observation"] = obs[i]
            dones[:] = True
            obs = self.reset()

        self._last_obs = obs
        return obs, rewards, dones, infos

    def close(self):
        pass

    def get_attr(self, attr_name, indices=None):
        return [getattr(self, attr_name, None)] * self.num_envs

    def set_attr(self, attr_name, value, indices=None):
        pass

    def env_method(self, method_name, *a, indices=None, **kw):
        return [None] * self.num_envs

    def env_is_wrapped(self, wrapper_class, indices=None):
        return [False] * self.num_envs

    def seed(self, seed=None):
        return [None] * self.num_envs


class _ConsoleWriter:
    def __init__(self, is_error: bool = False):
        self._is_error = is_error
        self._buffer = ""

    def write(self, s):
        if not s:
            return 0
        self._buffer += s
        while "\n" in self._buffer:
            line, self._buffer = self._buffer.split("\n", 1)
            line = line.rstrip()
            if line:
                if self._is_error:
                    fusion.Console.PrintError(line)
                else:
                    fusion.Console.Print(line)
        return len(s)

    def flush(self):
        if self._buffer.strip():
            if self._is_error:
                fusion.Console.PrintError(self._buffer.strip())
            else:
                fusion.Console.Print(self._buffer.strip())
        self._buffer = ""

    def isatty(self):
        return False


def _ensure_zip_ext(path: str) -> str:
    """Matches SB3's own save() behavior: appends .zip if not already present."""
    return path if path.endswith(".zip") else path + ".zip"


def _embed_vecnormalize(model_zip_path: str, vec_normalize) -> None:
    """Pickle the VecNormalize wrapper's running stats (env-less, via its own
    __getstate__) and append them as a second entry inside the model's own zip,
    so exactly one file represents 'this trained model + its environment'."""
    buf = io.BytesIO()
    pickle.dump(vec_normalize, buf)
    with zipfile.ZipFile(model_zip_path, "a", compression=zipfile.ZIP_DEFLATED) as zf:
        zf.writestr(_VECNORM_ZIP_ENTRY, buf.getvalue())


def _extract_vecnormalize(model_zip_path: str):
    """Returns the unpickled (env-less) VecNormalize object embedded in a model's zip,
    or None if this model has no bundled normalization stats."""
    with zipfile.ZipFile(model_zip_path, "r") as zf:
        if _VECNORM_ZIP_ENTRY not in zf.namelist():
            return None
        data = zf.read(_VECNORM_ZIP_ENTRY)
    return pickle.loads(data)


def train(algorithm: str, policy: str, total_timesteps: int, save_dir: str, start_from_model_path: str = "",
          model_name: str = "trained_model", hyperparams: dict | None = None,
          status_cb=None, metrics_cb=None, should_stop_cb=None,
          shard_interval: int = 0, shard_dir: str = ""):
    import sys
    import os

    sys.stdout = _ConsoleWriter(is_error=False)
    sys.stderr = _ConsoleWriter(is_error=True)

    from stable_baselines3 import PPO, SAC, A2C, DDPG, TD3
    from stable_baselines3.common.vec_env import DummyVecEnv, VecNormalize
    from stable_baselines3.common.monitor import Monitor
    from stable_baselines3.common.callbacks import BaseCallback, CheckpointCallback

    algos = {"PPO": PPO, "SAC": SAC, "A2C": A2C, "DDPG": DDPG, "TD3": TD3}
    if algorithm not in algos:
        raise ValueError(f"Unknown algorithm '{algorithm}'")

    hyperparams = hyperparams or {}

    fusionRL.Environment.is_training = True
    try:
        num_agents = fusionRL.Environment.get_num_agents()
        if num_agents > 1:
            if status_cb: status_cb(f"Building shared-policy self-play environment ({num_agents} agents)")
            vec_env = FusionMultiAgentVecEnv()
        else:
            if status_cb: status_cb("Building environment")
            base_env = FusionEnv()
            vec_env = DummyVecEnv([lambda: Monitor(base_env)])

        can_norm_obs = isinstance(vec_env.observation_space, spaces.Box)

        algo_cls = algos[algorithm]

        existing_path = None
        if start_from_model_path:
            existing_path = start_from_model_path
            if not os.path.exists(existing_path) and os.path.exists(existing_path + ".zip"):
                existing_path = existing_path + ".zip"
            if not os.path.exists(existing_path):
                raise ValueError(
                    f"start_from_model_path: file not found: {start_from_model_path}"
                )

        env = None
        if existing_path:
            try:
                restored = _extract_vecnormalize(existing_path)
            except Exception as e:
                fusion.Console.PrintError(
                    f"fusion_gym: failed to read bundled normalization stats from "
                    f"'{existing_path}' ({e}); starting with fresh statistics instead.")
                restored = None

            if restored is not None:
                if status_cb: status_cb("Restoring environment normalization stats")
                restored.set_venv(vec_env)
                restored.training = True
                env = restored
            else:
                fusion.Console.PrintWarning(
                    f"fusion_gym: '{existing_path}' has no bundled environment normalization "
                    "stats (older model, or trained without normalization). Resuming without "
                    "them may cause a temporary drop in performance while statistics re-stabilize.")

        if env is None:
            env = VecNormalize(vec_env, norm_obs=can_norm_obs, norm_reward=True)

        if existing_path:
            if status_cb: status_cb(f"Loading existing model from {existing_path}")
            model = algo_cls.load(existing_path, env=env)
        else:
            if status_cb: status_cb("Creating new model")

            try:
                model = algo_cls(policy, env, verbose=1, **hyperparams)
            except TypeError as e:
                raise ValueError(f"Invalid hyperparameter for {algorithm}: {e}") from e

        if status_cb: status_cb(f"Training {algorithm} for {total_timesteps} steps...")

        callbacks = []

        if should_stop_cb is not None:
            class _StopCallback(BaseCallback):
                def _on_step(self) -> bool:
                    if should_stop_cb():
                        if status_cb:
                            status_cb("Stop requested — saving model...")
                        return False
                    return True
            callbacks.append(_StopCallback())

        if shard_interval and shard_interval > 0:
            os.makedirs(shard_dir, exist_ok=True)

            class _ShardCallback(BaseCallback):
                def __init__(self, freq, out_dir, prefix, vec_env):
                    super().__init__()
                    self._freq = freq
                    self._out_dir = out_dir
                    self._prefix = prefix
                    self._vec_env = vec_env  # the VecNormalize wrapper, same object learn() is training

                def _on_step(self) -> bool:
                    if self.num_timesteps % self._freq == 0:
                        shard_path = os.path.join(
                            self._out_dir, f"{self._prefix}_{self.num_timesteps}_steps")
                        self.model.save(shard_path)
                        _embed_vecnormalize(_ensure_zip_ext(shard_path), self._vec_env)
                        if status_cb:
                            status_cb(f"Saved shard at {self.num_timesteps} steps")
                    return True

            callbacks.append(_ShardCallback(shard_interval, shard_dir, model_name, env))

        if metrics_cb is not None:
            from stable_baselines3.common.logger import configure, KVWriter

            class _MetricsWriter(KVWriter):
                def write(self, key_values, key_excluded=None, step=0):
                    data = {}
                    for key, value in key_values.items():
                        try:
                            data[key] = float(value)
                        except (TypeError, ValueError):
                            continue
                    if data:
                        metrics_cb(data)

                def close(self):
                    pass

            sb_logger = configure(folder=None, format_strings=["stdout"])
            sb_logger.output_formats.append(_MetricsWriter())
            model.set_logger(sb_logger)

        model.learn(total_timesteps=total_timesteps,
                    reset_num_timesteps=(not start_from_model_path),
                    callback=callbacks or None)

        os.makedirs(save_dir, exist_ok=True)
        save_path = os.path.join(save_dir, model_name)
        model.save(save_path)
        _embed_vecnormalize(_ensure_zip_ext(save_path), env)
        if status_cb: status_cb(f"Done, model saved to {save_path}.zip")
    finally:
        fusionRL.Environment.is_training = False
)PYCODE";

	void InstallFusionGymModule() {
		static bool installed = false;
		if (installed) return;
		installed = true;

		py::object sysModule = py::module_::import("sys");
		py::dict sysModules = sysModule.attr("modules");

		if (sysModules.contains("fusion_gym")) return;

		py::object typesModule = py::module_::import("types");
		py::object moduleObj = typesModule.attr("ModuleType")("fusion_gym");
		moduleObj.attr("__file__") = "<embedded fusion_gym>";

		py::object builtins = py::module_::import("builtins");
		py::object codeObj = builtins.attr("compile")(kFusionGymSource, "<embedded fusion_gym>", "exec");

		sysModules["fusion_gym"] = moduleObj;
		try {
			builtins.attr("exec")(codeObj, moduleObj.attr("__dict__"));
		}
		catch (const py::error_already_set&) {
			sysModules.attr("pop")("fusion_gym", py::none());
			Console::PrintError("PyBindings: failed to install embedded fusion_gym module: {}");
			throw;
		}
	}

	void RegisterRLBindings(py::module_& m) {
		py::module_ fusionRL = m.def_submodule("RL",
			"Fusion Reinforcement Learning bindings (requires the 'rl' package)");

		auto agentClass = py::class_<AgentComponent>(m, "AgentComponent")
			.def_property("enable",
				[](AgentComponent& self) { return self.Enabled; },
				[](AgentComponent& self, bool e) { self.SetEnabled(e); },
				"Whether this component is active")

			.def("add_observation", py::overload_cast<float>(&AgentComponent::AddObservation), py::arg("value"),
				"Append a single float to this frame's observation vector")
			.def("add_observation", [](AgentComponent& self, std::vector<float> values) {
			self.AddObservationVec(values);
				}, py::arg("values"),
					"Append multiple floats to this frame's observation vector")
			.def("set_observation", &AgentComponent::SetObservation, py::arg("values"),
				"Replace this frame's entire observation vector")
			.def("clear_observation", &AgentComponent::ClearObservation,
				"Clear the observation vector accumulated so far this frame")

			.def("add_reward", &AgentComponent::AddReward, py::arg("delta"),
				"Add delta to this episode's accumulated reward")
			.def("set_reward", &AgentComponent::SetReward, py::arg("value"),
				"Overwrite this step's reward with value")
			.def("end_episode", &AgentComponent::EndEpisode,
				"Mark the current episode as done, ending the RL rollout on the next step")

			.def("set_action_space", &AgentComponent::SetActionSpace, py::arg("space"),
				"Set this agent's action space to any gymnasium.spaces.Space instance "
				"(Discrete, Box, MultiDiscrete, MultiBinary).\n\n"
				"Example:\n"
				"    ```python\n"
				"    from gymnasium import spaces\n"
				"    self.agent.set_action_space(spaces.MultiDiscrete([3, 2, 2]))\n"
				"    ```\n"
				"Must be called (e.g. from OnStart) before training or inference.")
			.def_property_readonly("action_space", &AgentComponent::GetActionSpace,
				"The gymnasium.spaces.Space configured via set_action_space()")

			.def("set_observation_space", &AgentComponent::SetObservationSpace, py::arg("space"),
				"Optional. Override the observation space with any gymnasium.spaces.Space. "
				"If not set, a Box inferred from the length of accumulated add_observation() "
				"values is used automatically (previous default behavior).")
			.def_property_readonly("observation_space", &AgentComponent::GetObservationSpace,
				"The gymnasium.spaces.Space configured via set_observation_space(), or None if unset")

			.def_property_readonly("action", &AgentComponent::GetAction,
				"The most recent action, in whatever type matches the configured action_space "
				"(int for Discrete, list for Box/MultiDiscrete/MultiBinary).\n\n"
				"Example:\n"
				"    ```python\n"
				"    move_idx, jump, shoot = self.agent.action  # MultiDiscrete([3, 2, 2])\n"
				"    ```")

			.def_property_readonly("agent_id", [](AgentComponent& self) { return self.AgentId(); },
				"Unique id of this agent, used to key per-agent training state");

		EnableGetComponent<AgentComponent>(agentClass);
		EnableHasComponent<AgentComponent>(agentClass);
		RegisterComponentGetter<AgentComponent>(agentClass);
		EnableGetOwner<AgentComponent>(agentClass);
		RegisterComponentRemover<AgentComponent>(agentClass);
		RegisterComponentAdder<AgentComponent>(agentClass,
			[](Object& obj) { return std::make_unique<AgentComponent>(&obj); });
		EnableAddComponent<AgentComponent>(agentClass);
		EnableRemoveComponent<AgentComponent>(agentClass);
		EnableAddObject<AgentComponent>(agentClass);
		EnableAddChild<AgentComponent>(agentClass);
		EnableRemoveObject<AgentComponent>(agentClass);

		RegisterEnvironmentBindings(fusionRL);
		InstallFusionGymModule();
	}
}


std::string VirtualPathToModuleName(const std::string& virtualPath) {
	std::string path = virtualPath;
	const std::string prefix = "res://";
	if (path.rfind(prefix, 0) == 0) path = path.substr(prefix.size());
	if (path.size() >= 3 && path.substr(path.size() - 3) == ".py") {
		path = path.substr(0, path.size() - 3);
	}
	std::replace(path.begin(), path.end(), '/', '.');
	std::replace(path.begin(), path.end(), '\\', '.');
	return path;
}

py::object ImportScriptClass(const std::string& virtualSourcePath) {
	std::string moduleName = VirtualPathToModuleName(virtualSourcePath);
	std::filesystem::path absPath = FileManager::getInstance().VirtualToAbsolute(virtualSourcePath);

	py::gil_scoped_acquire gil;

	py::object sysModule = py::module_::import("sys");
	py::dict sysModules = sysModule.attr("modules");

	py::object moduleObj;

	if (sysModules.contains(moduleName)) {
		moduleObj = sysModules[moduleName.c_str()];
	}
	else if (const std::vector<uint8_t>* packedSource = ExportPackageReader::getInstance().Get(virtualSourcePath)) {
		std::string sourceCode(reinterpret_cast<const char*>(packedSource->data()), packedSource->size());

		py::object typesModule = py::module_::import("types");
		moduleObj = typesModule.attr("ModuleType")(moduleName);
		moduleObj.attr("__file__") = virtualSourcePath;

		py::object builtins = py::module_::import("builtins");
		py::object codeObj = builtins.attr("compile")(sourceCode, virtualSourcePath, "exec");

		sysModules[moduleName.c_str()] = moduleObj;
		try {
			builtins.attr("exec")(codeObj, moduleObj.attr("__dict__"));
		}
		catch (const py::error_already_set&) {
			sysModules.attr("pop")(moduleName, py::none());
			throw;
		}
	}
	else {
		py::object importlibUtil = py::module_::import("importlib.util");

		py::object spec = importlibUtil.attr("spec_from_file_location")(moduleName, absPath.string());
		if (spec.is_none()) {
			throw py::value_error("Failed to load script '" + virtualSourcePath +
				"': could not create a module spec for '" + absPath.string() + "'");
		}

		moduleObj = importlibUtil.attr("module_from_spec")(spec);

		sysModules[moduleName.c_str()] = moduleObj;

		try {
			spec.attr("loader").attr("exec_module")(moduleObj);
		}
		catch (const py::error_already_set&) {
			sysModules.attr("pop")(moduleName, py::none());
			throw;
		}
	}

	py::object fusionModule = py::module_::import("fusion");
	py::object scriptBaseClass = fusionModule.attr("Script");

	py::object foundClass;
	py::dict moduleDict = moduleObj.attr("__dict__");
	for (auto item : moduleDict) {
		py::object value = py::reinterpret_borrow<py::object>(item.second);
		if (!PyType_Check(value.ptr())) continue;
		if (value.is(scriptBaseClass)) continue;

		int isSub = PyObject_IsSubclass(value.ptr(), scriptBaseClass.ptr());
		if (isSub != 1) { if (isSub < 0) PyErr_Clear(); continue; }

		if (py::str(value.attr("__module__")).cast<std::string>() == moduleName) {
			foundClass = value;
			break;
		}
	}

	if (!foundClass) {
		throw py::value_error("Failed to load script '" + virtualSourcePath +
			"': no class inheriting from Script found in module '" + moduleName + "'");
	}

	RegisterScriptClassAsComponentType(foundClass, virtualSourcePath);
	return foundClass;
}

void ResetDynamicComponentRegistries() {
	ResetDynamicComponentRegistriesImpl();
}

void RegisterEngineBindings(py::module_& m) {
	m.doc() = "Fusion engine scripting API";
	RegisterMathBindings(m);
	RegisterPhysicsBindings(m);
	RegisterFileBindings(m);
	RegisterRendererBindings(m);
	RegisterShapeBindings(m);
	RegisterConstraintBindings(m);
	RegisterScriptBindings(m);
	RegisterInputBindings(m);
	RegisterConsoleBindings(m);
	RegisterComponentBindings(m);
	RegisterSceneBindings(m);
	RegisterObjectBindings(m);
	InstallPackageImportHook(m);

	if (PackageManager::getInstance().IsPackageInstalled("rl")) {
		RegisterRLBindings(m);
	}
}