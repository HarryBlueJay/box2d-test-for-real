#include "DrawableObject.h"

DrawableObject::DrawableObject(sf::Transformable* _transform, float _parallaxFactor) :
	transform(_transform),
	parallaxFactor(_parallaxFactor),
	texture(nullptr) {
	shader = new sf::Shader();
	if (sf::Shader::isAvailable()) {
		shader->loadFromFile("resources\\shaders\\Source.frag", sf::Shader::Type::Fragment);
	}
}
DrawableObject::~DrawableObject() {
	if (texture) {
		delete texture;
		texture = nullptr;
	}
}
void DrawableObject::draw(sf::RenderWindow& window) {
	sf::Vector2f center = window.getView().getCenter();
	sf::Vector2f position = transform->getPosition();
	transform->setPosition(position - center + center / parallaxFactor);
	window.draw(*dynamic_cast<sf::Drawable*>(transform), shader);
	transform->setPosition(position);
}
void DrawableObject::addTexture(const std::string& texturePath) {
	texture = new sf::Texture(texturePath);
	texture->setSmooth(false);
	getConvexShape()->setTexture(texture);
}