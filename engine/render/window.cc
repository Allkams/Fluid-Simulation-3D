// 
// Copyright 2023 Alexander Marklund (Allkams02@gmail.com)
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of this softwareand associated
// documentation files(the �Software�), to deal in the Software without restriction, including without limitation
// the rights to use, copy, modify, merge, publish, distribute, sublicense, and /or sell copies of the Software,
// and to permit persons to whom the Software is furnished to do so, subject to the following conditions :
//
// The above copyright noticeand this permission notice shall be included in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED �AS IS�, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
// INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
// IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN 
// AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR
// THE USE OR OTHER DEALINGS IN THE SOFTWARE.
//

#include "config.h"
#include "window.h"
#include <imgui.h>
#include "imgui_impl_opengl3.h"
#include "imgui_impl_glfw.h"
#include "input/inputManager.h"

namespace DISPLAY
{

#ifdef __WIN32__
#define APICALLTYPE __stdcall
#else
#define APICALLTYPE
#endif

	static void GLAPIENTRY
	GLDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity,
					GLsizei length, const GLchar* message, const void* userParam)
	{
		const char* src = "?";
		switch (source) {
		case GL_DEBUG_SOURCE_API:             src = "API"; break;
		case GL_DEBUG_SOURCE_WINDOW_SYSTEM:   src = "WINDOW"; break;
		case GL_DEBUG_SOURCE_SHADER_COMPILER: src = "SHADER"; break;
		case GL_DEBUG_SOURCE_THIRD_PARTY:     src = "3RD PARTY"; break;
		case GL_DEBUG_SOURCE_APPLICATION:     src = "APP"; break;
		case GL_DEBUG_SOURCE_OTHER:           src = "OTHER"; break;
		}

		const char* typ = "?";
		switch (type) {
		case GL_DEBUG_TYPE_ERROR:               typ = "ERROR"; break;
		case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: typ = "DEPRECATED"; break;
		case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  typ = "UNDEFINED"; break;
		case GL_DEBUG_TYPE_PORTABILITY:         typ = "PORTABILITY"; break;
		case GL_DEBUG_TYPE_PERFORMANCE:         typ = "PERFORMANCE"; break;
		case GL_DEBUG_TYPE_MARKER:              typ = "MARKER"; break;
		case GL_DEBUG_TYPE_PUSH_GROUP:          typ = "PUSH GROUP"; break;
		case GL_DEBUG_TYPE_POP_GROUP:           typ = "POP GROUP"; break;
		case GL_DEBUG_TYPE_OTHER:               typ = "OTHER"; break;
		}

		const char* sev = "?";
		switch (severity) {
		case GL_DEBUG_SEVERITY_HIGH:         sev = "HIGH"; break;
		case GL_DEBUG_SEVERITY_MEDIUM:       sev = "MEDIUM"; break;
		case GL_DEBUG_SEVERITY_LOW:          sev = "LOW"; break;
		case GL_DEBUG_SEVERITY_NOTIFICATION: sev = "NOTIFICATION"; break;
		}

		printf("[GL %s] [%s] [%s] id=%u: %s\n", sev, src, typ, id, message);

		if (severity == GL_DEBUG_SEVERITY_HIGH)
		{
#if defined(_MSC_VER)
			__debugbreak();
#else
			raise(SIGTRAP);   // #include <csignal>
#endif
		}
	}
	
	static void GLFWErrorCallback(int error, const char* description)
	{
		fprintf(stderr, "[GLFW ERROR] code=0x%X: %s\n", error, description ? description : "(no description)");
	}

	int32 Window::WindowCount = 0;

	Window::Window() : window(nullptr), width(1900), height(1060)
	{
		//Empty
	}

	Window::~Window()
	{
		//Empty
	}

	bool Window::Open()
	{
		if (Window::WindowCount == 0)
		{
			glfwSetErrorCallback(GLFWErrorCallback);
			if (!glfwInit()) return false;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
		glfwWindowHint(GLFW_RED_BITS, 8);
		glfwWindowHint(GLFW_GREEN_BITS, 8);
		glfwWindowHint(GLFW_BLUE_BITS, 8);
		glfwWindowHint(GLFW_SRGB_CAPABLE, GL_TRUE);
		
		this->window = glfwCreateWindow(this->width, this->height, "Spectrawise-Engine", NULL, NULL);
		
		
		if (this->window == nullptr)
		{
			printf("[ WINDOW ] : Failed to create GLFW Window! \n");
			glfwTerminate();
			return false;
		}
		
		
		glfwMakeContextCurrent(this->window);
		
		if (nullptr != this->window && WindowCount == 0)
		{
			GLenum res = glewInit();
			if (GLEW_OK != res)
			{
				/* Problem: glewInit failed, something is seriously wrong. */
				fprintf(stderr, "Error: %s\n", glewGetErrorString(res));
				glfwDestroyWindow(this->window);
				this->window = nullptr;
				return false;
			}
			fprintf(stdout, "Status: Using GLEW %s\n", glewGetString(GLEW_VERSION));
			fprintf(stdout, "Status: Using OpenGL %s\n", glGetString(GL_VERSION));

			const GLubyte* vendor = glGetString(GL_VENDOR);
			const GLubyte* renderer = glGetString(GL_RENDERER);
			printf("GPU Vendor: %s\n", vendor);
			printf("GPU Render Device: %s\n", renderer);

			if (!(GLEW_VERSION_4_0))
			{
				printf("[WARNING]: OpenGL 4.0+ is not supported on this hardware!\n");
				glfwDestroyWindow(this->window);
				this->window = nullptr;
				return false;
			}

			// setup debug callback
			glEnable(GL_DEBUG_OUTPUT);
			glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
			glDebugMessageCallback(GLDebugCallback, NULL);
			GLuint unusedIds;
			glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, &unusedIds, true);

			// Mute noisy ids from NVIDIA
			GLuint noisyIds[] = { 131185, 131169, 131204, 131218 };
			glDebugMessageControl(GL_DEBUG_SOURCE_API, GL_DEBUG_TYPE_OTHER, GL_DONT_CARE,
                      (GLsizei)(sizeof(noisyIds) / sizeof(noisyIds[0])), noisyIds, GL_FALSE);

			// setup stuff
			glEnable(GL_FRAMEBUFFER_SRGB);
			glEnable(GL_MULTISAMPLE);

			// disable vsync
			glfwSwapInterval(0);

			// setup viewport
			glViewport(0, 0, this->width, this->height);
		}

		glfwSetWindowUserPointer(this->window, this);
		glfwSetKeyCallback(this->window, Window::StaticKeyPressCallback);
		glfwSetMouseButtonCallback(this->window, Window::StaticMousePressCallback);
		glfwSetCursorPosCallback(this->window, Window::StaticMouseMoveCallback);
		glfwSetCursorEnterCallback(this->window, Window::StaticMouseEnterLeaveCallback);
		glfwSetScrollCallback(this->window, Window::StaticMouseScrollCallback);
		glfwSetWindowSizeCallback(this->window, Window::StaticWindowResizeCallback);
		glfwSetWindowCloseCallback(window, Window::StaticCloseCallback);
		glfwSetWindowFocusCallback(window, Window::StaticFocusCallback);
		glfwSetCharCallback(window, Window::StaticCharCallback);
		glfwSetDropCallback(window, Window::StaticDropCallback);

		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		io.DisplaySize = { (float)width, (float)height };
		io.DeltaTime = 1 / 60.0f;
		//io.PixelCenterOffset = 0.0f;
		//io.FontTexUvForWhite = ImVec2(1, 1);
		//io.RenderDrawListsFn = ImguiDrawFunction;

		ImGui_ImplGlfw_InitForOpenGL(this->window, false);
		ImGui_ImplOpenGL3_Init();

		// load default font
		ImFontConfig config;
		config.OversampleH = 3;
		config.OversampleV = 1;
#if _WIN32
		ImFont* font = io.Fonts->AddFontFromFileTTF("c:/windows/fonts/tahoma.ttf", 14, &config);
#else
		ImFont* font = io.Fonts->AddFontFromFileTTF("/usr/share/fonts/truetype/freefont/FreeSans.ttf", 18, &config);
#endif

		unsigned char* buffer;
		int width, height, channels;
		io.Fonts->GetTexDataAsRGBA32(&buffer, &width, &height, &channels);

		glfwSetCharCallback(window, ImGui_ImplGlfw_CharCallback);

		//glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

		InputSystem::InputHandler::CreateHandler();

		// increase window count and return result
		Window::WindowCount++;

		return true;
	}

	bool Window::Close()
	{
		if (this->window == nullptr) return true;
		glfwDestroyWindow(this->window);
		this->window = nullptr;
		Window::WindowCount--;
		if (Window::WindowCount == 0)
		{
			ImGui_ImplOpenGL3_Shutdown();
			ImGui_ImplGlfw_Shutdown();
			ImGui::DestroyContext();
			glfwTerminate();
		}
		return true;
	}

	const bool Window::IsOpen()
	{
		return !glfwWindowShouldClose(this->window);
	}

	bool Window::ProcessInput(int32 key)
	{
		return (glfwGetKey(this->window, key) == GLFW_PRESS);
	}

	void Window::Update()
	{
		InputSystem::InputHandler::BeginFrame();
		//glfwSwapBuffers(this->window);
		glfwPollEvents();
	}

	void Window::SwapBuffers()
	{
		if (this->window)
		{
			ImGui_ImplOpenGL3_NewFrame();
			ImGui_ImplGlfw_NewFrame();

			ImGui::NewFrame();
			if (nullptr != this->uiFunc)
				this->uiFunc();

			ImGui::Render();
			ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
			glfwSwapBuffers(this->window);
		}
	}

	void Window::setSize(int32 width, int32 height)
	{
		reSize(width, height);
		this->width = width;
		this->height = height;
	}
	void Window::setSize(glm::vec2 size)
	{
		reSize(size.x, size.y);
		this->width = size.x;
		this->height = size.y;
	}
	glm::vec2 Window::getSize() { return glm::vec2(this->width, this->height); }

	void Window::setTitle(std::string title)
	{
		this->title = title;
		if (nullptr != this->window) glfwSetWindowTitle(this->window, this->title.c_str());
	}

	std::string Window::getTitle()
	{
		return this->title;
	}

	void Window::reSize(int32 width, int32 height)
	{
		if (nullptr != this->window)
		{
			glfwSetWindowSize(this->window, width, height);
			glViewport(0, 0, this->width, this->height);
		}
	}

	void
		Window::StaticKeyPressCallback(GLFWwindow* win, int32 key, int32 scancode, int32 action, int32 mods)
	{
		Window* window = (Window*)glfwGetWindowUserPointer(win);
		InputSystem::InputHandler::HandleKeyEvent(key, scancode, action, mods);
		if (ImGui::IsAnyItemHovered())
		{
			ImGui_ImplGlfw_KeyCallback(win, key, scancode, action, mods);
		}
		else if (nullptr != window->keyPressCallback)
			window->keyPressCallback(key, scancode, action, mods);

		//Input::InputHandler::HandleKeyEvent(key, scancode, action, mods);
	}

	//------------------------------------------------------------------------------
	/**
	*/
	void
		Window::StaticMousePressCallback(GLFWwindow* win, int32 button, int32 action, int32 mods)
	{
		Window* window = (Window*)glfwGetWindowUserPointer(win);
		
		ImGui_ImplGlfw_MouseButtonCallback(win, button, action, mods);
		InputSystem::InputHandler::HandleMousePressEvent(button, action, mods);

		if (nullptr != window->mousePressCallback)
			window->mousePressCallback(button, action, mods);

		//Input::InputHandler::HandleMousePressEvent(button, action, mods);
	}

	//------------------------------------------------------------------------------
	/**
	*/
	void
		Window::StaticMouseMoveCallback(GLFWwindow* win, float64 x, float64 y)
	{
		Window* window = (Window*)glfwGetWindowUserPointer(win);
		if (nullptr != window->mouseMoveCallback)
			window->mouseMoveCallback(x, y);
		InputSystem::InputHandler::HandleMouseMoveEvent(x, y);
	}

	//------------------------------------------------------------------------------
	/**
	*/
	void
		Window::StaticMouseEnterLeaveCallback(GLFWwindow* win, int32 mode)
	{
		Window* window = (Window*)glfwGetWindowUserPointer(win);
		if (nullptr != window->mouseLeaveEnterCallback) window->mouseLeaveEnterCallback(mode == 0);
	}

	//------------------------------------------------------------------------------
	/**
	*/
	void
		Window::StaticMouseScrollCallback(GLFWwindow* win, float64 x, float64 y)
	{
		Window* window = (Window*)glfwGetWindowUserPointer(win);
		if (ImGui::IsAnyItemHovered())
		{
			ImGui_ImplGlfw_ScrollCallback(win, x, y);
		}
		else if (nullptr != window->mouseScrollCallback) window->mouseScrollCallback(x, y);
	}

	//------------------------------------------------------------------------------
	/**
	*/
	void
		Window::StaticWindowResizeCallback(GLFWwindow* win, int32 x, int32 y)
	{
		Window* window = (Window*)glfwGetWindowUserPointer(win);
		window->width = x;
		window->height = y;
		window->reSize(x,y);
		if (nullptr != window->windowResizeCallback)
			window->windowResizeCallback(x, y);
	}

	//------------------------------------------------------------------------------
	/**
	*/
	void
		Window::StaticCloseCallback(GLFWwindow* window)
	{
	}

	//------------------------------------------------------------------------------
	/**
	*/
	void
		Window::StaticFocusCallback(GLFWwindow* window, int focus)
	{
		// empty for now
	}

	//------------------------------------------------------------------------------
	/**
	*/
	void
		Window::StaticCharCallback(GLFWwindow* window, unsigned int key)
	{
		if (ImGui::IsAnyItemHovered())
		{
			ImGui_ImplGlfw_CharCallback(window, key);
		}
	}

	//------------------------------------------------------------------------------
	/**
	*/
	void
		Window::StaticDropCallback(GLFWwindow* window, int files, const char** args)
	{
		// empty for now
	}

	void
		Window::GetMousePos(float64& x, float64& y)
	{
		glfwGetCursorPos(this->window, &x, &y);
	}
}