//#define  FREEGLUT_LIB_PRAGMAS  0

#pragma warning(push)
#pragma warning(disable:4311)		// convert void* to long
#pragma warning(disable:4312)		// convert long to void*

#include <iostream>
#include "GL/gl3w.h"
#include <string>
#include <stack>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/matrix_inverse.hpp"


#include "cube.h"
#include "cow.h"
#include "bunny.h"
#include "checkedFloor.h"
#include "models/vboteapot.h"
#include "models/Sphere.h"
#include "models/vbotorus.h"
#include "models/viking_room.h"
#include "models/Ogre.h"

#include "Viewer.h"
#include "Program.h"
#include "Loader.h"
#include "SkyBox.h"


#pragma warning(pop)


class MyGlWindow {
public:
	MyGlWindow(int w, int h);
	~MyGlWindow();
	void draw();
	void setSize(int w, int h) { m_width = w; m_height = h; }
	void setAspect(float r) { m_viewer->setAspectRatio(r); }

	//fix it to use smart pointers
	std::unique_ptr<Viewer> m_viewer;
private:
	int m_width;
	int m_height;
	void initialize();

	//std::unique_ptr<colorCube> m_cube;
	std::unique_ptr<MeshCow> m_cow;
	std::unique_ptr<MeshBunny> m_bunny;
	std::unique_ptr<Plane> m_floor;
	//std::unique_ptr<CheckedFloor> m_floor;
	std::unique_ptr<VBOTeapot> m_teapot;
	std::unique_ptr<VBOTeapot> m_teapot2;
	std::unique_ptr<VBOTorus> m_torus;
	std::unique_ptr<Sphere> m_sphere;
	std::unique_ptr<MeshVikingRoom> m_vikingroom;
	std::unique_ptr<MeshOgre> m_ogre;

	std::unique_ptr<SkyBox> m_skybox;
	std::unique_ptr<Program> m_skyboxreflection;


	std::unique_ptr<ShaderProgram> m_shader;
	std::unique_ptr<Program> m_shaderbasic;
	std::unique_ptr<Program> m_shaderNew;
	std::unique_ptr<Program> m_shaderlight;
	std::unique_ptr<Program> m_shaderlightblinn;
	std::unique_ptr<Program> m_shadernormalmapping;
	std::unique_ptr<Program> m_shadertoon;
	std::unique_ptr<Program> m_shadersilhouette;

};
