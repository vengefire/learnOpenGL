#include "config.h"
#include "openGL/shaders/ShaderProgram.h"
#include "openGL/core/OpenGLCore.h"
#include "scene/camera/base/CameraBase.h"

#include "stb_image_impl.h"
#include "openGL/lighting/SolidColoredLight.h"
#include "openGL/model/EntityModelBase.h"
#include "openGL/model/ModelBase.h"
#include "openGL/primitives/PrimitiveFactory.h"
#include "scene/object/ObjectBase.h"

int main()
{
  try
  {
    auto pCore = std::make_shared<scene::OpenGLCore>(3, 3);
    pCore->createWindow(800, 600, "Learn OpenGL");

    auto inputEvent = pCore->get_process_input_event();
    auto renderEvent = pCore->get_render_event();
    auto mouseInputEvent = pCore->get_mouse_input_event();

    // Setup the camera
    auto camera = scene::CameraBase::Create(0, "Main Camera", pCore, glm::vec3(2.0f, 2.0f, -7.0f), glm::vec3(0.0f, 0.0f, 0.0f));

    // Default shader program for coloured vertices
    auto defaultColouredVertexShader = std::make_shared<scene::ShaderProgram>("Default Coloured Shader");
    defaultColouredVertexShader->load_shader_from_file("./res/shaders/shader.vs", GL_VERTEX_SHADER);
    defaultColouredVertexShader->load_shader_from_file("./res/shaders/shader.fs", GL_FRAGMENT_SHADER);
    defaultColouredVertexShader->linkProgram();

    // Texture shader program for textured vertices
    auto texturedVertexShader = std::make_shared<scene::ShaderProgram>("Textured Shader Program");
    texturedVertexShader->load_shader_from_file("./res/shaders/texturedshader.vs", GL_VERTEX_SHADER);
    texturedVertexShader->load_shader_from_file("./res/shaders/texturedshader.fs", GL_FRAGMENT_SHADER);
    texturedVertexShader->linkProgram();

    // Default shader program for coloured vertices
    // First setup the simple colored light...
    auto lightedColouredVertexShader = std::make_shared<scene::ShaderProgram>("Lighted Coloured Shader");
    lightedColouredVertexShader->load_shader_from_file("./res/shaders/colored_normals_shader.vs", GL_VERTEX_SHADER);
    lightedColouredVertexShader->load_shader_from_file("./res/shaders/light-shader.fs", GL_FRAGMENT_SHADER);
    lightedColouredVertexShader->linkProgram();

    // A couple test models using the factories...
    auto generate_model = [camera](const std::shared_ptr<scene::ShaderProgram>& shader,
                                   scene::PrimitiveFactory::EPrimitiveType primitive_type,
                                   glm::vec3 dimensions, glm::vec4 default_color = glm::vec4(0.5f))
    {
      auto primitive = scene::PrimitiveFactory::create_primitive(primitive_type, dimensions);
      primitive->Mesh.DefaultColor = default_color; // Set the default color for the primitive
      return std::make_shared<scene::EntityModelBase>(primitive->Mesh, shader);
    };

    auto generate_segmented_model = [camera](const std::shared_ptr<scene::ShaderProgram>& shader,
                                             scene::PrimitiveFactory::ESegmentedPrimitiveType
                                             primitive_type,
                                             glm::vec3 dimensions, glm::vec3 segments,
                                             glm::vec4 default_color = glm::vec4(0.5f))
    {
      auto primitive = scene::PrimitiveFactory::create_segmented_primitive(
        primitive_type, dimensions, segments);
      primitive->Mesh.DefaultColor = default_color; // Set the default color for the primitive
      return std::make_shared<scene::EntityModelBase>(primitive->Mesh, shader);
    };

    auto grid_model = generate_segmented_model(defaultColouredVertexShader,
                                               scene::PrimitiveFactory::GridLines,
                                               glm::vec3(10.0f, 10.0f, 10.0f), glm::vec3(11.0f, 11.0f, 11.0f),
                                               glm::vec4(0.0f));

    auto circle_model = generate_segmented_model(lightedColouredVertexShader,
                                                 scene::PrimitiveFactory::Circle, glm::vec3(1.0f),
                                                 glm::vec3(32, 0, 0), glm::vec4(0.1f, 0.2f, 0.3f, 1.0f));
    circle_model->Position() = glm::vec3(-2.0f, 2.0f, -1.0f);
    circle_model->Orientation() = glm::vec3(10.0f, 45.0f, 0.0f);
    circle_model->Scale() = glm::vec3(1.2f);
    

    auto plane_model = generate_segmented_model(lightedColouredVertexShader,
                                                scene::PrimitiveFactory::Plane,
                                                glm::vec3(2.0f, 2.0f, 0.0f), glm::vec3(1, 1, 0), glm::vec4(0.5f, 0.2f, 0.7f, 1.0f));
    plane_model->Position() = glm::vec3(0.0f, -2.0f, 0.0f);
    plane_model->Orientation() = glm::vec3(90.0f, 0.0f, 0.0f);
    

    auto triangle_Model = generate_model(lightedColouredVertexShader, scene::PrimitiveFactory::Triangle,
                                         glm::vec3(1.0f), glm::vec4(0.8f, 0.1f, 0.1f, 1.0f));
    triangle_Model->Position() = glm::vec3(-2.0f, 2.0f, -4.0f);
    

    auto cube_model = generate_model(lightedColouredVertexShader, scene::PrimitiveFactory::Cube, glm::vec3(1.0f), glm::vec4(1.0f, 0.1f, 0.1f, 1.0f));
    cube_model->set_texture_from_file("./res/textures/container.jpg");
    cube_model->set_texture_from_file("./res/textures/awesomeface.jpg");
    cube_model->Orientation() = glm::vec3(12.0f, 12.0f, 12.0f);
    

    auto sphere_model = generate_segmented_model(defaultColouredVertexShader,
                                                 scene::PrimitiveFactory::UVSphere, glm::vec3(1.0f),
                                                 glm::vec3(16, 12, 0), glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));

    auto solidColoredLight = std::make_shared<scene::SolidColoredLight>(glm::vec4(0.75f), sphere_model->Mesh, defaultColouredVertexShader);
    solidColoredLight->Position()->PropertyValue += glm::vec3(2.0f, 2.0f, -3.0f);
    solidColoredLight->Scale() = glm::vec3(0.7f);

    auto sphere_model2 = generate_segmented_model(lightedColouredVertexShader,
      scene::PrimitiveFactory::UVSphere, glm::vec3(1.0f),
      glm::vec3(16, 16, 0), glm::vec4(0.753f, 0.753f, 0.753f, 1.0f));
    sphere_model2->Position()->PropertyValue += glm::vec3(0.0f, 1.75f, -0.5f);
    sphere_model2->Scale() = glm::vec3(0.75f);

    pCore->addModel(grid_model);
    pCore->addModel(circle_model);
    pCore->addModel(plane_model);
    pCore->addModel(triangle_Model);
    pCore->addModel(cube_model);
    pCore->addModel(solidColoredLight);
    pCore->addModel(sphere_model2);

    //camera->set_position(glm::vec3(0.0f, 2.0f, 5.0f)); // Set the camera position

    lightedColouredVertexShader->OnRender = [solidColoredLight, camera, sphere_model](std::shared_ptr<scene::ShaderProgram> shader)
      {
        float x = solidColoredLight->Position()->PropertyValue.x + 0.001f * sin(glfwGetTime());
        float y = solidColoredLight->Position()->PropertyValue.y + 0.001f * cos(glfwGetTime());
        float z = solidColoredLight->Position()->PropertyValue.z + 0.001f * sin(glfwGetTime());
        solidColoredLight->Position() = glm::vec3(x, y, z);
        shader->use();
        shader->set_vec4("lightColor", solidColoredLight->Color.PropertyValue);
        shader->set_vec3("lightPosition", solidColoredLight->Position()->PropertyValue);
        shader->set_vec3("cameraPosition", camera->Position()->PropertyValue);
        shader->set_float("ambientLightStrength", 0.1f);
        shader->set_float("diffuseLightStrength", 0.25f);
        shader->set_float("specularStrength", 0.7f);
        shader->set_int("specularFocus", 32);
        // camera->LookAt(solidColoredLight->Position()->PropertyValue);
      };

    cube_model->Orientation()->AddEventBehavior(
      renderEvent,
      framework::add(glm::vec3(0.1f))
      );

    pCore->enable_depth_testing();
    //pCore->toggleWireFrameMode();

    camera->LookAt(sphere_model2->Position()->PropertyValue);

	scene::ObjectBase obj(1, "Test Object");
	auto objId = *obj.Properties().Id();
	auto objName = *obj.Properties().Name();

    pCore->run(camera);

    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Exception: " << e.what() << '\n';
    return -1;
  }
  catch (...)
  {
    std::cerr << "Unknown exception occurred." << '\n';
    return -1;
  }
}
