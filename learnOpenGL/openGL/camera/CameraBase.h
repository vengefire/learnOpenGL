#pragma once

#include <algorithm>
#include <glm/detail/type_vec.hpp>
#include <glm/detail/type_vec3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "../core/OpenGLCore.h"
#include "../entity/EntityBase.h"
#include "../core/events/ProcessInputEvent.h"
#include "../core/events/FrameRenderEvent.h"
#include "../core/events/MouseInputEvent.h"

namespace openGL
{
	class CameraBase : public EntityBase
	{
	protected:
		CameraBase() : first_mouse_(true)
		{
		}

	public:
		CameraBase(int id, std::string name, const std::shared_ptr<OpenGLCore>& pCore, glm::vec3 position, glm::vec3 camera_target)
			: EntityBase(id, name), m_pCore(pCore), first_mouse_(true)
		{
			CameraBase::initialize_entity_properties();
			set_position(position);
			// Initialize the front vector to point towards the camera target
			front_ = glm::normalize(camera_target - Position->PropertyValue);
			
			yaw_ = glm::degrees(atan2(front_.z, front_.x));
			pitch_ = glm::degrees(asin(front_.y));

			// Calculate the right vector as the cross product of the front vector and the default world up vector
			right_ = glm::normalize(glm::cross(front_, glm::vec3(0.0f, 1.0f, 0.0f)));
			// Calculate the up vector as the cross product of the right vector and the front vector
			up_ = glm::normalize(glm::cross(right_, front_));

			if (m_pCore)
			{
				auto renderEvent = m_pCore->get_render_event();
                  CameraSpeed->AddEventBehavior(
					renderEvent, [this](const FrameRenderEventData& frameRenderEventData)
					{
						return handleRenderEventForCameraSpeedProperty(
							std::forward<decltype(frameRenderEventData)>(frameRenderEventData));
					});

				auto inputEvent = m_pCore->get_process_input_event();
				Position->AddEventBehavior(
					inputEvent, [this](const ProcessInputEventData& processInputEventData)
					{
						return handleInputEventForPositionProperty(
							std::forward<decltype(processInputEventData)>(processInputEventData));
					});

				auto mouseEvent = m_pCore->get_mouse_input_event();
				CameraZoom->AddEventBehavior(
					mouseEvent, [this](const MouseInputEventData& mouseInputEventData)
					{
						return handleInputEventForCameraZoom(
							std::forward<decltype(mouseInputEventData)>(mouseInputEventData));
					});

				Orientation->AddEventBehavior(
					mouseEvent, [this](const MouseInputEventData& mouseInputEventData)
					{
						return handleInputEventForOrientationProperty(
							std::forward<decltype(mouseInputEventData)>(mouseInputEventData));
					});

				ViewportSize->AddEventBehavior(
					m_pCore->get_event<ViewPortChangeEvent>(),
					[this](const ViewPortChangeEventData& viewPortChangeEventData)
					{
						return handleFrameBufferSetEventForViewportSize(
							std::forward<decltype(viewPortChangeEventData)>(viewPortChangeEventData));
					});
			}
		}

		void LookAt(glm::vec3 cameraTarget)
		{
			// Initialize the front vector to point towards the camera target
			front_ = glm::normalize(cameraTarget - Position->PropertyValue);

			yaw_ = glm::degrees(atan2(front_.z, front_.x));
			pitch_ = glm::degrees(asin(front_.y));

			// Calculate the right vector as the cross product of the front vector and the default world up vector
			right_ = glm::normalize(glm::cross(front_, glm::vec3(0.0f, 1.0f, 0.0f)));
			// Calculate the up vector as the cross product of the right vector and the front vector
			up_ = glm::normalize(glm::cross(right_, front_));
		}

		//---------------------------------------------------------------
		// Property Event Handlers
		using PropertyBehaviorFloatData = framework::tPropertyBehaviorData<
			framework::TPropertyBase<float>>;

		PropertyBehaviorFloatData handleRenderEventForCameraSpeedProperty(
			const FrameRenderEventData& eventData)
		{
			float cameraSpeed = eventData.delta_time * 1.0f; // Adjust camera speed based on delta time
			return {cameraSpeed, framework::ePropertyBehaviorTypeSet};
		}

		// Handle zooming in and out
		PropertyBehaviorFloatData handleInputEventForCameraZoom(const MouseInputEventData& eventData)
		{
			return {eventData.y_offset, framework::ePropertyBehaviorTypeDeduct};
		}

		using PropertyBehaviorVec2Data = framework::tPropertyBehaviorData<
			framework::TPropertyBase<glm::vec2>>;

		PropertyBehaviorVec2Data handleFrameBufferSetEventForViewportSize(
			const ViewPortChangeEventData& data)
		{
			return {glm::vec2{data.width, data.height}, framework::ePropertyBehaviorTypeSet};
		}

		using PropertyBehaviorVec3Data = framework::tPropertyBehaviorData<
			framework::TPropertyBase<glm::vec3>>;

		PropertyBehaviorVec3Data handleInputEventForPositionProperty(
			const ProcessInputEventData& eventData)
		{
			glm::vec3 newPosition = Position->PropertyValue;
			if (enable_camera_movement_z)
			{
				if (glfwGetKey(eventData.window, GLFW_KEY_W) == GLFW_PRESS)
				{
					newPosition += front_ * CameraSpeed->PropertyValue;
				}
				else if (glfwGetKey(eventData.window, GLFW_KEY_S) == GLFW_PRESS)
				{
					newPosition -= front_ * CameraSpeed->PropertyValue;
				}
			}

			if (enable_camera_movement_x)
			{
				if (glfwGetKey(eventData.window, GLFW_KEY_A) == GLFW_PRESS)
				{
					newPosition -= right_ * CameraSpeed->PropertyValue;
				}
				else if (glfwGetKey(eventData.window, GLFW_KEY_D) == GLFW_PRESS)
				{
					newPosition += right_ * CameraSpeed->PropertyValue;
				}
			}

			if (enable_camera_movement_y)
			{
				if (glfwGetKey(eventData.window, GLFW_KEY_R) == GLFW_PRESS)
				{
					newPosition -= glm::normalize(glm::cross(front_, right_)) * CameraSpeed->PropertyValue;
				}
				else if (glfwGetKey(eventData.window, GLFW_KEY_F) == GLFW_PRESS)
				{
					newPosition += glm::normalize(glm::cross(front_, right_)) * CameraSpeed->PropertyValue;
				}
			}
			return {EntityProperty3Vec(newPosition), framework::ePropertyBehaviorTypeSet};
		}

		PropertyBehaviorVec3Data handleInputEventForOrientationProperty(const MouseInputEventData& eventData)
		{
			if (first_mouse_)
			{
				last_x_ = eventData.x_pos; // Initialize lastX_ with the current mouse position
				last_y_ = eventData.y_pos; // Initialize lastY_ with the current mouse position
				first_mouse_ = false; // Set the flag to false after the first mouse movement
			}

			if ((eventData.x_pos == 0.0 && eventData.y_pos == 0.0) || (!enable_pitch && !enable_yaw))
			{
				return {glm::vec3{0.0f}, framework::ePropertyBehaviorTypeIgnore};
				// Ignore event with zero position
			}

			glm::vec3 newOrientation = Orientation->PropertyValue;

			handle_yaw_offset(eventData);
			handle_pitch_offset(eventData);
			update_camera_vectors();

			return {glm::vec3{0.0f}, framework::ePropertyBehaviorTypeIgnore};
		}

		//---------------------------------------------------------------

		static std::shared_ptr<CameraBase> Create(int id, std::string name,
		                                          const std::shared_ptr<OpenGLCore>& pCore, glm::vec3 position,
		                                          glm::vec3 camera_target)
		{
			auto newCamera = std::make_shared<CameraBase>(id, name, pCore, position, camera_target);
			return newCamera;
		}

		~CameraBase() override = default;

		virtual glm::mat4 getViewMatrix()
		{
			return glm::lookAt(Position->PropertyValue, Position->PropertyValue + front_, up_);
		}

		float near_plane_ = 0.1f;
		float far_plane_ = 100.0f;
		float get_aspect_ratio() { return ViewportSize->PropertyValue.x / ViewportSize->PropertyValue.y; }

		virtual glm::mat4 get_projection_matrix()
		{
			return getProjectionMatrix(get_aspect_ratio(), near_plane_, far_plane_);
		}

		virtual glm::mat4 getProjectionMatrix(float aspect_ratio, float near_plane, float far_plane)
		{
			return glm::perspective(glm::radians(CameraZoom->PropertyValue), aspect_ratio, near_plane, far_plane);
			//return glm::ortho(-5.0f,5.0f,-5 / get_aspect_ratio(),5 / get_aspect_ratio(), -10.0f, 10.0f);
		}

		void handle_yaw_offset(const MouseInputEventData& eventData)
		{
			if (enable_yaw)
			{
				auto xOffSet = eventData.x_pos - last_x_;
				last_x_ = eventData.x_pos;
				xOffSet *= yaw_sensitivity_;
				yaw_ += xOffSet;
			}
		}

		void handle_pitch_offset(const MouseInputEventData& eventData)
		{
			if (enable_pitch)
			{
				auto yOffSet = last_y_ - eventData.y_pos; // Invert y-axis for mouse movement
				last_y_ = eventData.y_pos;
				yOffSet *= pitch_sensitivity_;
				pitch_ += yOffSet;
				// Clamp the pitch value to prevent flipping
				pitch_ = std::min(pitch_, 89.0f);
				pitch_ = std::max(pitch_, -89.0f);
			}
		}

		void update_camera_vectors()
		{
			// Update the front vector based on yaw and pitch
			glm::vec3 front;
			front.x = cos(glm::radians(yaw_)) * cos(glm::radians(pitch_));
			front.y = sin(glm::radians(pitch_));
			front.z = sin(glm::radians(yaw_)) * cos(glm::radians(pitch_));
			front_ = glm::normalize(front);

			// Update the right and up vectors
			right_ = glm::normalize(glm::cross(front_, glm::vec3(0.0f, 1.0f, 0.0f)));
			up_ = glm::normalize(glm::cross(right_, front_));
		}

	protected:
		bool m_restrict_orientation_change_to_rmb_down = false;

		bool enable_yaw = true; // Orientation about the y-axis (yaw)
		bool enable_pitch = true; // Orientation about the x-axis (pitch)
		bool enable_roll = true; // Orientation about the z-axis (roll)
		bool enable_camera_zoom = true; // Enable or disable camera zoom
		bool enable_camera_movement_x = true; // Enable or disable camera movement along the x-axis
		bool enable_camera_movement_y = true; // Enable or disable camera movement along the y-axis
		bool enable_camera_movement_z = true; // Enable or disable camera movement along the z-axis

		glm::vec3 front_;
		glm::vec3 right_;
		glm::vec3 up_;

		//float camera_zoom_ = 45.0f;  // Default "zoom" level for the camera, aka field of view (FOV)
		EntityPropertyBool m_mouse_capture_rmb = false;
		EntityPropertyBool m_mouse_capture_lmb = false;
		std::shared_ptr<OpenGLCore> m_pCore;

		void initialize_entity_properties() override
		{
			this->add_property<EntityPropertyFloat>("CameraSpeed", 0.05f);
			this->add_property<EntityPropertyFloat>("CameraZoom", EntityPropertyFloat(45.0f, 1.0f, 70.0f));
			this->add_property<EntityProperty2Vec>("ViewportSize",
			                                       EntityProperty2Vec(glm::vec2(800.0f, 600.0f),
			                                                          glm::vec2(320.0f, 240.0f),
			                                                          glm::vec2(3840.0f, 2160.0f)));
		}

		float yaw_sensitivity_ = 0.1f;
		float pitch_sensitivity_ = 0.1f;
		float roll_sensitivity_ = 0.1f;
		float last_x_ = 400, last_y_ = 300;
		float yaw_ = -90.0f; // Yaw
		float pitch_ = 0.0f; // Pitch
		float roll_ = 0.0f; // Roll
		bool first_mouse_ = true;
		// Properties
	public:

		[[nodiscard]] std::shared_ptr<EntityPropertyFloat> camera_speed() const
		{
			return std::static_pointer_cast<EntityPropertyFloat>(_properties.at("CameraSpeed"));
		}

		void set_camera_speed(const float& speed)
		{
			*camera_speed() = speed;
		}

		__declspec(property(get = camera_speed, put = set_camera_speed)) std::shared_ptr<EntityPropertyFloat>
		CameraSpeed;

		[[nodiscard]] std::shared_ptr<EntityPropertyFloat> camera_zoom() const
		{
			return std::static_pointer_cast<EntityPropertyFloat>(_properties.at("CameraZoom"));
		}

		void set_camera_zoom(const float& zoom)
		{
			*camera_zoom() = zoom;
		}

		__declspec(property(get = camera_zoom, put = set_camera_zoom)) std::shared_ptr<EntityPropertyFloat> CameraZoom;

		[[nodiscard]] std::shared_ptr<EntityProperty2Vec> viewport_size() const
		{
			return std::static_pointer_cast<EntityProperty2Vec>(_properties.at("ViewportSize"));
		}

		void set_viewport_size(const glm::vec2& size)
		{
			*viewport_size() = size;
		}

		__declspec(property(get = viewport_size, put = set_viewport_size)) std::shared_ptr<EntityProperty2Vec>
		ViewportSize;
	};
}
