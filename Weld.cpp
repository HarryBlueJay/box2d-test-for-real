#include "Weld.h"
#include "BasicIncludes.h"
extern b2WorldId worldId;
extern std::vector<b2BodyId> objectIds;
void Weld::start() {
	b2WeldJointDef jointDef = b2DefaultWeldJointDef();
	jointDef.bodyIdA = objectA->getBodyId();
	jointDef.bodyIdB = objectIds[objectB];
	jointDef.localAnchorA = b2Body_GetWorldCenterOfMass(jointDef.bodyIdA) - b2Body_GetWorldCenterOfMass(jointDef.bodyIdB);
	//jointDef.localAnchorA = b2Body_GetPosition(jointDef.bodyIdA) - b2Body_GetPosition(jointDef.bodyIdB);
	jointDef.collideConnected = false;

	b2Body_SetType(jointDef.bodyIdA, b2_dynamicBody);
	b2JointId joint = b2CreateWeldJoint(worldId, &jointDef);
}
void Weld::update(float deltaTime) {
	objectA->move();
}