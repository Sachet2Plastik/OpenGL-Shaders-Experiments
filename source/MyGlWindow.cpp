
#define GLM_ENABLE_EXPERIMENTAL
#include "MyGlWindow.h"
#include <vector>
#include <GLFW/glfw3.h>

#include <glm/gtx/string_cast.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "SpotLight.h"

static float DEFAULT_VIEW_POINT[3] = { 10, 10, 10 };
static float DEFAULT_VIEW_CENTER[3] = { 0, 0, 0 };
static float DEFAULT_UP_VECTOR[3] = { 0, 1, 0 };

//fix it to use smart pointers
//std::unique_ptr<ShaderProgram> shaderProgram = nullptr;
std::unique_ptr<Program> program = nullptr;

MyGlWindow::MyGlWindow(int w, int h)
//==========================================================================
{

	m_width = w;
	m_height = h;
	// m_cube = nullptr;
	// m_cow = nullptr;
	//m_bunny = nullptr;

	glm::vec3 viewPoint(DEFAULT_VIEW_POINT[0], DEFAULT_VIEW_POINT[1], DEFAULT_VIEW_POINT[2]);
	glm::vec3 viewCenter(DEFAULT_VIEW_CENTER[0], DEFAULT_VIEW_CENTER[1], DEFAULT_VIEW_CENTER[2]);
	glm::vec3 upVector(DEFAULT_UP_VECTOR[0], DEFAULT_UP_VECTOR[1], DEFAULT_UP_VECTOR[2]);

	float aspect = (w / (float) h);
	//fix it to use smart pointers
	m_viewer = std::make_unique<Viewer>(viewPoint, viewCenter, upVector, 60.0, aspect);


	initialize();
}

glm::mat4 lookAt(glm::vec3 pos, glm::vec3 look, glm::vec3 up)
{
	glm::vec3 zaxis = glm::normalize(pos - look);
	glm::vec3 xaxis = glm::normalize(glm::cross(up,zaxis));
	glm::vec3 yaxis = glm::normalize(glm::cross(zaxis,xaxis));

	glm::mat4 R;
	
	R[0] = glm::vec4(xaxis.x, yaxis.x, zaxis.x, 0.0f);
	R[1] = glm::vec4(xaxis.y, yaxis.y, zaxis.y, 0.0f);
	R[2] = glm::vec4(xaxis.z, yaxis.z, zaxis.z, 0.0f);
	R[3] = glm::vec4(0.0f,0.0f,0.0f,1.0f);
	
	glm::mat4 T;

	T[0] = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
	T[1] = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
	T[2] = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);
	T[3] = glm::vec4(-pos.x, -pos.y, -pos.z, 1.0f);

	
	return R*T;
}


glm::mat4 perspective(float fov, float aspect, float n, float f)
{
	glm::mat4 P(0.0f);

	const float tanHalfFOV = tan(glm::radians(fov) / 2.0f);

	float A = (-f - n) / (f - n);
	float B = (2 * (n * f)) / ( n - f);

	P[0] = glm::vec4(1.0f / (aspect * tanHalfFOV), 0, 0, 0);
	P[1] = glm::vec4(0, 1.0 / tanHalfFOV, 0, 0);
	P[2] = glm::vec4(0, 0, A, -1.0f);
	P[3] = glm::vec4(0, 0, B, 0.0f);

	return P;
}

double lastTime = glfwGetTime();
double passed = 0;
float rotationAngle = 0.0f;
float rotationSpeed = glm::radians(10.f);
void MyGlWindow::draw(void)
{
	double currentTime = glfwGetTime();
	double deltaTime = currentTime - lastTime;
	passed += deltaTime;
	lastTime = currentTime;
	//m_shader->use();
	//m_shaderNew->BindProgram();

	// camera
	// 1. camera position
	// 2. where the camera is looking at (point)
	// 3. up vector (0,1,0)
	glm::vec3 camPos = m_viewer->getViewPoint();
	glm::vec3 camLook = m_viewer->getViewCenter();
	glm::vec3 camUp = m_viewer->getUpVector();
	glm::mat4 view(1.0f);
	view = lookAt(camPos, camLook, camUp);

	glm::mat4 projection(1.0f);
	projection = perspective(45.f, 1.0f*m_width/m_height, 0.1f, 500.0f);

	glm::vec3 lightPos(5,5,5); // for point light
	glm::vec3 lightIntensity(1,1,1); // for point light

/*
	Spot spot{};
	std::vector<glm::vec3> objectsPos = {
		{0.0f, 0.0f, 0.0f},
		{20.0f, 0.0f, 0.0f},
		{-30.0f, 0.0f, 0.0f}
	};
	static int index = 0;

	if (passed >= 2)
	{
		index = (index + 1) % 3;
		passed = 0;
	}

	spot.direction = glm::normalize(objectsPos[index] - glm::xyz(spot.position) );*/
	Spot spot{};

	GLfloat shininess = 16.0f;

	glm::vec3 Ka(0.3, 0.3, 0.3);
	glm::vec3 Kd(1, 1, 1);
	glm::vec3 Ks(0.3, 0.3, 0.3);

	/*m_shaderlightblinn->BindProgram();
	m_shaderlightblinn->SetVector("spot.position", spot.position);
	m_shaderlightblinn->SetVector("spot.direction", spot.direction);
	m_shaderlightblinn->SetVector("spot.intensity", spot.intensity);
	m_shaderlightblinn->SetFloat("spot.exponent", spot.exponent);
	m_shaderlightblinn->SetFloat("spot.cutoff", spot.cutoff);
	m_shaderlightblinn->SetFloat("spot.innercutoff", spot.innerCutoff);
	//m_shaderlightblinn->SetVector("lightPos", lightPos);
	//m_shaderlightblinn->SetVector("lightIntensity", lightIntensity);
	m_shaderlightblinn->SetVector("viewPos", camPos);

	//m_shaderlight->SetVector("Ia", Ia);
	//m_shaderlight->SetVector("Id", Id);
	//m_shaderlight->SetVector("Is", Is);
	m_shaderlightblinn->SetVector("Ka", Ka);
	m_shaderlightblinn->SetVector("Kd", Kd);
	m_shaderlightblinn->SetVector("Ks", Ks);
	m_shaderlightblinn->SetFloat("shininess", shininess);*/




	glm::mat4 model(1.0f);
	// rotationAngle += rotationSpeed * deltaTime;
	// model = glm::rotate(model, glm::radians(-90.f), glm::vec3(1.0f, 0.0f, 0.0f));
	// //model = glm::rotate(model, rotationAngle, glm::vec3(0.0f, 1.0f, 0.0f));
	// model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
	// m_shaderlightblinn->SetMatrix("normalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
	glm::mat4 mvp = projection * view * model;
	// m_shaderlightblinn->SetMatrix("model", model);
	// m_shaderlightblinn->SetMatrix("mvp", mvp);
	// //m_bunny->draw(m_shaderlightblinn);
	// m_vikingroom->draw(m_shaderlightblinn);

	/*
	model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	m_shaderlightblinn->SetMatrix("normalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
	mvp = projection * view * model;
	m_shaderlightblinn->SetMatrix("model", model);
	m_shaderlightblinn->SetMatrix("mvp", mvp);
	m_teapot->draw();


	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(20.0f, 0.0f, 0.0f));
	model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	m_shaderlightblinn->SetMatrix("normalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
	mvp = projection * view * model;
	m_shaderlightblinn->SetMatrix("model", model);
	m_shaderlightblinn->SetMatrix("mvp", mvp);
	m_torus->draw();


	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(-30.0f, 0.0f, 0.0f));
	m_shaderlightblinn->SetMatrix("normalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
	mvp = projection * view * model;
	m_shaderlightblinn->SetMatrix("model", model);
	m_shaderlightblinn->SetMatrix("mvp", mvp);
	m_sphere->draw();


	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(0.0f, -40.0f, 0.0f));
	m_shaderlightblinn->SetMatrix("normalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
	mvp = projection * view * model;
	m_shaderlightblinn->SetMatrix("model", model);
	m_shaderlightblinn->SetMatrix("mvp", mvp);
	m_floor->draw();
	m_shaderlightblinn->UnbindProgram();*/

	// ================ Normal Mapping ======================
	/*m_shadernormalmapping->BindProgram();
	m_shadernormalmapping->SetVector("spot.position", spot.position);
	m_shadernormalmapping->SetVector("spot.direction", spot.direction);
	m_shadernormalmapping->SetVector("spot.intensity", spot.intensity);
	m_shadernormalmapping->SetFloat("spot.exponent", spot.exponent);
	m_shadernormalmapping->SetFloat("spot.cutoff", spot.cutoff);
	m_shadernormalmapping->SetFloat("spot.innercutoff", spot.innerCutoff);
	m_shadernormalmapping->SetVector("viewPos", camPos);

	m_shadernormalmapping->SetVector("Ka", Ka);
	m_shadernormalmapping->SetVector("Kd", Kd);
	m_shadernormalmapping->SetVector("Ks", Ks);
	m_shadernormalmapping->SetFloat("shininess", shininess);


	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
	m_shadernormalmapping->SetMatrix("normalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
	mvp = projection * view * model;
	m_shadernormalmapping->SetMatrix("model", model);
	m_shadernormalmapping->SetMatrix("mvp", mvp);
	m_ogre->draw(m_shadernormalmapping);
	m_shadernormalmapping->UnbindProgram();

	m_shadernormalmapping->BindProgram();
	m_shadernormalmapping->SetVector("spot.position", spot.position + glm::vec4(0.0,50.0,0.0,1.0));
	m_shadernormalmapping->SetVector("spot.direction", spot.direction);
	m_shadernormalmapping->SetVector("spot.intensity", spot.intensity);
	m_shadernormalmapping->SetFloat("spot.exponent", spot.exponent);
	m_shadernormalmapping->SetFloat("spot.cutoff", spot.cutoff);
	m_shadernormalmapping->SetFloat("spot.innercutoff", spot.innerCutoff);
	m_shadernormalmapping->SetVector("viewPos", camPos);

	m_shadernormalmapping->SetVector("Ka", Ka);
	m_shadernormalmapping->SetVector("Kd", Kd);
	m_shadernormalmapping->SetVector("Ks", Ks);
	m_shadernormalmapping->SetFloat("shininess", shininess);

	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(0.0f, 50.0f, 0.0f));
	model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0,0.0,0.0));
	m_shadernormalmapping->SetMatrix("normalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
	mvp = projection * view * model;
	m_shadernormalmapping->SetMatrix("model", model);
	m_shadernormalmapping->SetMatrix("mvp", mvp);
	m_vikingroom->draw(m_shadernormalmapping);
	m_shadernormalmapping->UnbindProgram();*/

	// ====================TOON SHADER + silhouette====================
/*
	m_shadersilhouette->BindProgram();

	m_shadersilhouette->SetFloat("u_offset", 0.1f);
	m_shadersilhouette->SetVector("u_color", glm::vec3(0.0f,0.0f,0.0f));
	m_shadersilhouette->SetVector("resolution", glm::vec2(m_width, m_height));


	model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	mvp = projection * view * model;
	m_shadersilhouette->SetMatrix("mvp", mvp);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_FRONT);
	m_teapot2->draw();
	m_shadersilhouette->UnbindProgram();

	m_shadertoon->BindProgram();

	m_shadertoon->SetVector("lightPos", lightPos);
	m_shadertoon->SetVector("lightIntensity", lightIntensity);
	m_shadertoon->SetVector("Ka", Ka);
	m_shadertoon->SetVector("Kd", Kd);
	m_shadertoon->SetVector("Ks", Ks);
	m_shadertoon->SetFloat("shininess", shininess);
	m_shadertoon->SetVector("viewPos", camPos);
	m_shadertoon->SetVector("resolution", glm::vec2(m_width, m_height));


	//model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	m_shadertoon->SetMatrix("normalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
	mvp = projection * view * model;
	m_shadertoon->SetMatrix("model", model);
	m_shadertoon->SetMatrix("mvp", mvp);
	glCullFace(GL_BACK);
	m_teapot->draw();
	m_shadertoon->UnbindProgram();



	glDisable( GL_CULL_FACE ); // disable culling
	glEnable( GL_DEPTH_TEST );
	glDepthMask( GL_TRUE );
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
*/

	// =============Skybox Reflection========
	m_skyboxreflection->BindProgram();

	m_skyboxreflection->SetFloat("ReflectFactor", 0.85f);
	m_skyboxreflection->SetFloat("etaR", 0.65f);
	m_skyboxreflection->SetFloat("etaG", 0.67f);
	m_skyboxreflection->SetFloat("etaB", 0.69f);
	m_skyboxreflection->SetVector("MaterialColor", glm::vec4(.2f, .2f, .2f, 1.0f));
	glm::mat4 view2 = glm::mat4(glm::mat3(view));

	mvp = projection * view2 * model;

	m_skyboxreflection->SetMatrix("MVP", mvp);

	glDepthMask(GL_FALSE);
	m_skyboxreflection->SetBool("DrawSkyBox", GL_TRUE);
	m_skybox->draw(m_skyboxreflection);
	glDepthMask(GL_TRUE);
	m_skyboxreflection->SetBool("DrawSkyBox", GL_FALSE);
	model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
	//model = glm::scale(model, glm::vec3(0.5f,0.5f,0.5f));
	m_skyboxreflection->SetMatrix("NormalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
	m_skyboxreflection->SetMatrix("ModelMat", model);
	m_skyboxreflection->SetVector("WorldCameraPos", camPos);

	mvp = projection * view * model;
	m_skyboxreflection->SetMatrix("MVP", mvp);
	//m_bunny->draw(m_skyboxreflection);
	m_sphere->draw();
	m_skyboxreflection->UnbindProgram();


}

MyGlWindow::~MyGlWindow()
{

}


void MyGlWindow::initialize()
{
	//m_cube = std::make_unique<colorCube>();
	//m_cow = std::make_unique<MeshCow>();
	m_bunny = std::make_unique<MeshBunny>();
	m_teapot = std::make_unique<VBOTeapot>(8, glm::mat4(1.0f));
	m_teapot2 = std::make_unique<VBOTeapot>(8, glm::mat4(1.0f));
	//m_torus = std::make_unique<VBOTorus>(1.0f, 0.5f, 32, 32);
	m_sphere = std::make_unique<Sphere>(15, 25, 25);
	//m_vikingroom = std::make_unique<MeshVikingRoom>();
	//m_ogre = std::make_unique<MeshOgre>();

	m_skybox = std::make_unique<SkyBox>();

	//m_floor = std::make_unique<CheckedFloor>(20,20);
	//m_floor = std::make_unique<Plane>(20,10);

	try
	{
		//m_shaderNew = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/bunny.vert", "shaders/bunny.frag"));
		//m_shaderNew = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/cow.vert", "shaders/cow.frag"));
		m_shaderbasic = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/simple.vert", "shaders/simple.frag"));
		m_shaderlight = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/phong-frag.vert", "shaders/phong-frag.frag"));
		//m_shaderlightblinn = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/phong-blinn.vert", "shaders/phong-blinn.frag"));
		m_shaderlightblinn = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/phong-spotlight.vert", "shaders/phong-spotlight.frag"));
		m_shadernormalmapping = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/phong-spotlight-TexNorm.vert", "shaders/phong-spotlight-TexNorm.frag"));
		//		m_shaderlight = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/phong-vert.vert", "shaders/phong-vert.frag"));
		//m_shaderlight = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/light.vert", "shaders/light.frag"));
		m_shadertoon = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/toon.vert", "shaders/toon.frag"));
		m_shadersilhouette = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/silhouette.vert", "shaders/silhouette.frag"));
		m_skyboxreflection = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/skybox.vert", "shaders/skybox.frag"));


	} catch (const std::runtime_error& e)
	{
		std::cerr << "Shader Error: " << e.what() << std::endl;
		std::cerr << "Failed to load shader" << std::endl;
		exit(1);
	} catch (const std::exception& e)
	{
		std::cerr << "Unexpected exception: " << e.what() << std::endl;
		exit(1);
	}

}

