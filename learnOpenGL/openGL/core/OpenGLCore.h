#pragma once

#include "../../config.h"
#include "../../framework/events/EventPublisher.h"
#include "../../framework/events/TEventSubscriberBase.h"
#include "events/FrameRenderEvent.h"
#include "events/MouseInputEvent.h"
#include "events/ProcessInputEvent.h"
#include "events/ViewPortChangeEvent.h"


namespace openGL
{
	class CameraBase;
	class ModelBase;
}

namespace openGL
{
	class OpenGLCore
		: public framework::EventPublisher,
		  public framework::TEventSubscriberBase<ProcessInputEventData>,
		  public framework::TEventSubscriberBase<ViewPortChangeEventData>,
	      public std::enable_shared_from_this<OpenGLCore>
	{
	public:
		void handle_event(std::shared_ptr<ViewPortChangeEventData> pEventData) override;
		static void glfwFramebufferSizeCallbackWrapper(GLFWwindow* window, int width, int height);

		std::shared_ptr<ProcessInputEvent> get_process_input_event() const
		{
			return get_event<ProcessInputEvent>();
		}

		void handle_event(std::shared_ptr<ProcessInputEventData> pEventData) override;

		std::shared_ptr<FrameRenderEvent> get_render_event()
		{
			return get_event<FrameRenderEvent>();
		}

		std::shared_ptr<MouseInputEvent> get_mouse_input_event()
		{
			return get_event<MouseInputEvent>();
		}

		OpenGLCore(int majorVersion, int minorVersion);
		~OpenGLCore() override;
		void createWindow(int width, int height, const char* title);
		void run(std::shared_ptr<CameraBase> camera) const;
		void toggleWireFrameMode();
		void toggleCursorCaptureMode();
		void enable_depth_testing() const;
		void ConfigureMouseEvents();
		void ConfigureInputEvents();
		void ConfigureFrameRenderEvents();
		void create_glfw_window(int width, int height, const char* title);
		static void set_current_context(GLFWwindow* pWindow);
		static void initialize_glad();
		void set_viewport_and_framebuffer_callback(int width, int height);
		std::shared_ptr<GLFWwindow> getWindow();

		void addModel(std::shared_ptr<ModelBase> model);

	protected:
		void init(int majorVersion, int minorVersion);
		static void processInput(GLFWwindow* window);

	private:
		bool cursorCaptureMode = false;
		bool wireFrameMode = false;
		std::shared_ptr<GLFWwindow> pWindow_;
		std::vector<std::shared_ptr<ModelBase>> models_;
	};
}
