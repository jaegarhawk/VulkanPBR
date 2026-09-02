#pragma once

#include <iostream>
#include <memory> // smart pointers
#include <utility> // custom define functions

// GLM block
#define GLM_FORCE_ZERO_TO_ONE // depth buffer
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// GLFW block
#define GLFW_INCLUDE_VULKAN // ex glfwcreatewindowsurface
#include <GLFW/glfw3.h>


namespace VKFW {
	template<class T>
	using Ref = std::shared_ptr<T>;

	template<class T>
	using Scope = std::unique_ptr<T>;

	template<class T>
	using WeakRef = std::weak_ptr<T>; 

	template<class T,class...Args>
	[[nodiscard]] inline Ref<T> MakeRef(Args&&... args) {
		return std::make_shared<T>(std::forward<Args>(args)...);
	}
} // namespace VKFW