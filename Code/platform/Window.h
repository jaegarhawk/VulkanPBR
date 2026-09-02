#pragma once
#include "../Common.h"

namespace VKFW::platform {
	class Window {
	public:
		Window(int width, int height);
		~Window();

		bool shouldClose() const;
		void pollEvents();
	
	private:
		GLFWwindow* mWindow;
		int mWidth, mHeight;
	};
}