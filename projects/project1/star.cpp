#include <cmath>
#include "star.h"
#define PI 3.141592654
Star::Star(const glm::vec2& position, float rotation, float radius, float aspect)
	: _position(position), _rotation(rotation), _radius(radius) {
	// TODO: assemble the vertex data of the star
	// write your code here
	// -------------------------------------
	// for (int i = 0; i < 5; ++i) {
	//     _vertices.push_back( ... );
	// }
	// -------------------------------------

	//计算出每个顶点的坐标，然后系统会根据三个顶点一组的方式绘制出三角形。
	for (int i = 0; i < 5; i++)
	{
		glm::vec2 vertice;
		//内半径=外半径*(3-4sin^2(18°))
		float inradius = radius / 2.61803;
		
		//第一个三角形
		vertice = { position[0] + radius * cos(PI / 2 - rotation) / aspect,(position[1] + radius * sin(PI / 2 - rotation)) };
		_vertices.push_back(vertice);
		vertice = { position[0] + radius * cos(13 * PI / 10 - rotation) / aspect ,(position[1] + radius * sin(13 * PI / 10 - rotation))  };
		_vertices.push_back(vertice);
		vertice = { position[0] + inradius * cos(-PI / 10 - rotation) / aspect ,(position[1] + inradius * sin(-PI / 10 - rotation))  };
		_vertices.push_back(vertice);
		
		
		//第二个三角形
		vertice = { position[0] + radius * cos(PI / 10 - rotation) / aspect ,(position[1] + radius * sin(PI / 10 - rotation)) };
		_vertices.push_back(vertice);
		vertice = { position[0] + radius * cos(9 * PI / 10 - rotation) / aspect ,(position[1] + radius * sin(9 * PI / 10 - rotation))  };
		_vertices.push_back(vertice);
		vertice = { position[0] + inradius * cos(3 * PI / 2 - rotation) / aspect ,(position[1] + inradius * sin(3 * PI / 2 - rotation))  };
		_vertices.push_back(vertice);
		
		
		//第三个三角形
		vertice = { position[0] + radius * cos(PI / 2 - rotation) / aspect ,(position[1] + radius * sin(PI / 2 - rotation)) };
		_vertices.push_back(vertice);
		vertice = { position[0] + radius * cos(-3 * PI / 10 - rotation) / aspect ,(position[1] + radius * sin(-3 * PI / 10 - rotation))  };
		_vertices.push_back(vertice);
		vertice = { position[0] + inradius * cos(11 * PI / 10 - rotation) / aspect ,(position[1] + inradius * sin(11 * PI / 10 - rotation))  };
		_vertices.push_back(vertice);
		
	}
	
	glGenVertexArrays(1, &_vao);
	glGenBuffers(1, &_vbo);

	glBindVertexArray(_vao);
	glBindBuffer(GL_ARRAY_BUFFER, _vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec2) * _vertices.size(), _vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void*)0);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);
}

Star::Star(Star&& rhs) noexcept
	: _position(rhs._position), _rotation(rhs._rotation), _radius(rhs._radius),
	_vao(rhs._vao), _vbo(rhs._vbo) {
	rhs._vao = 0;
	rhs._vbo = 0;
}

Star::~Star() {
	if (_vbo) {
		glDeleteVertexArrays(1, &_vbo);
		_vbo = 0;
	}

	if (_vao) {
		glDeleteVertexArrays(1, &_vao);
		_vao = 0;
	}
}

void Star::draw() const {
	glBindVertexArray(_vao);
	glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(_vertices.size()));
}