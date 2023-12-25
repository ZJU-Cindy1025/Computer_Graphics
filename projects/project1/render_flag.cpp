#include "render_flag.h"
#define PI 3.141592654
RenderFlag::RenderFlag(const Options& options): Application(options) {
	// create star shader
	const char* vsCode =
		"#version 330 core\n"
		"layout(location = 0) in vec2 aPosition;\n"
		"void main() {\n"
		"	gl_Position = vec4(aPosition, 0.0f, 1.0f);\n"
		"}\n";

	const char* fsCode =
		"#version 330 core\n"
		"out vec4 fragColor;\n"
		"void main() {\n"
		"	fragColor = vec4(1.0f, 0.870f, 0.0f, 1.0f);\n"
		"}\n";

	_starShader.reset(new GLSLProgram);
	_starShader->attachVertexShader(vsCode);
	_starShader->attachFragmentShader(fsCode);
	_starShader->link();

	// TODO: create 5 stars
	// hint: 
	// aspect_of_the_window = _windowWidth / _windowHeight
	// write your code here
	// ---------------------------------------------------------------
	// _stars[i].reset(new Star(ndc_position, rotation_in_radians, size_of_star, aspect_of_the_window));
	// ---------------------------------------------------------------
	//要把每颗星的位置，半径，旋转角度之类的东西传进去用来实例化对象
	//中间是0，上下左右±1，角度顺时针
	float theta1 = (1.3 * PI - (PI + atan(3.0 / 5)));
	float theta2 = (1.3 * PI - (PI + atan(1.0 / 6)));
	float theta3 = (1.3 * PI - (PI + atan(-2.0 / 7)));
	float theta4 = (1.3 * PI - (PI + atan(-4.0 / 5)));

	_stars[0].reset(new Star(glm::vec2(-1.0 / 15 * 10, 1.0 / 10 * 5), 0     , 1.0 / 10 * 3, 1.5));
	_stars[1].reset(new Star(glm::vec2(-1.0 / 15 * 05, 1.0 / 10 * 8), theta1, 1.0 / 10 * 1, 1.5));
	_stars[2].reset(new Star(glm::vec2(-1.0 / 15 * 03, 1.0 / 10 * 6), theta2, 1.0 / 10 * 1, 1.5));
	_stars[3].reset(new Star(glm::vec2(-1.0 / 15 * 03, 1.0 / 10 * 3), theta3, 1.0 / 10 * 1, 1.5));
	_stars[4].reset(new Star(glm::vec2(-1.0 / 15 * 05, 1.0 / 10 * 1), theta4, 1.0 / 10 * 1, 1.5));
}

void RenderFlag::handleInput() {
	// do nothing
}

void RenderFlag::renderFrame() {
	showFpsInWindowTitle();

	// we use background as the flag
	glClearColor(0.87f, 0.161f, 0.063f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	_starShader->use();
	for (int i = 0; i < 5; ++i) {
		if (_stars[i] != nullptr) {
			_stars[i]->draw();
		}
	}
}