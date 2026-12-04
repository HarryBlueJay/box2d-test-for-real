#include "ShaderManager.h"

ShaderManager::ShaderManager() {
	time = 0.0f;
	if (!sf::Shader::isAvailable()) {
		return;
	}
	for (int i = 0; i < ShaderType::Total; i++) {
		shaders.push_back(sf::Shader());
	}
	bool _ = shaders[ShaderType::Default].loadFromFile("resources\\shaders\\Source.vert", "resources\\shaders\\Source.frag");
}

sf::Shader* ShaderManager::getShader(ShaderType index) {
	return &shaders[index];
}
void ShaderManager::update(float deltaTime) {
	time += deltaTime;
	for (sf::Shader& shader : shaders) {
		shader.setUniform("time", time);
	}
}