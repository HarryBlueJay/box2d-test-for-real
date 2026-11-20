#pragma once
#include "BasicIncludes.h"
#include "Singleton.h"
enum ShaderType {
	Default = 0,
	Total
};
class ShaderManager : public Singleton<ShaderManager> {
private:
	float time;
	std::vector<sf::Shader> shaders = {};
public:
	ShaderManager();
	sf::Shader* getShader(ShaderType index);
	void update(float deltaTime) override;
};