#pragma once

#include "BasicActors.h"
#include <iostream>
#include <iomanip>

namespace PhysicsEngine
{
	using namespace std;

	//a list of colours: Circus Palette
	static const PxVec3 color_palette[] = {PxVec3(46.f/255.f,9.f/255.f,39.f/255.f),PxVec3(217.f/255.f,0.f/255.f,0.f/255.f),
		PxVec3(255.f/255.f,45.f/255.f,0.f/255.f),PxVec3(255.f/255.f,140.f/255.f,54.f/255.f),PxVec3(4.f/255.f,117.f/255.f,111.f/255.f),PxVec3(64.f/255.f,163.f/255.f,51.f/255.f)};

	//pyramid vertices
	static PxVec3 pyramid_verts[] = {PxVec3(0,1,0), PxVec3(1,0,0), PxVec3(-1,0,0), PxVec3(0,0,1), PxVec3(0,0,-1)};
	//pyramid triangles: a list of three vertices for each triangle e.g. the first triangle consists of vertices 1, 4 and 0
	//vertices have to be specified in a counter-clockwise order to assure the correct shading in rendering
	static PxU32 pyramid_trigs[] = {1, 4, 0, 3, 1, 0, 2, 3, 0, 4, 2, 0, 3, 2, 1, 2, 4, 1};

	class Pyramid : public ConvexMesh
	{
	public:
		Pyramid(PxTransform pose=PxTransform(PxIdentity), PxReal density=1.f) :
			ConvexMesh(vector<PxVec3>(begin(pyramid_verts),end(pyramid_verts)), pose, density)
		{
		}
	};

	class PyramidStatic : public TriangleMesh
	{
	public:
		PyramidStatic(PxTransform pose=PxTransform(PxIdentity)) :
			TriangleMesh(vector<PxVec3>(begin(pyramid_verts),end(pyramid_verts)), vector<PxU32>(begin(pyramid_trigs),end(pyramid_trigs)), pose)
		{
		}
	};

	///Custom scene class
	class MyScene : public Scene
	{
		Plane* plane;
		Box* box;
		Box* box2;
		Capsule* capsule;
		CompoundObject* compound;
		Box* boxArray[20];

	public:
		///A custom scene class
		void SetVisualisation()
		{
			px_scene->setVisualizationParameter(PxVisualizationParameter::eSCALE, 1.0f);
			px_scene->setVisualizationParameter(PxVisualizationParameter::eCOLLISION_SHAPES, 1.0f);
			px_scene->setVisualizationParameter(PxVisualizationParameter::eBODY_AXES, 2.0f);
			px_scene->setVisualizationParameter(PxVisualizationParameter::eBODY_LIN_VELOCITY, 1.0f);
		}

		//Custom scene initialisation
		virtual void CustomInit() 
		{
			SetVisualisation();			

			GetMaterial()->setDynamicFriction(.2f);

			plane = new Plane();
			plane->Color(PxVec3(210.f/255.f,210.f/255.f,210.f/255.f));
			Add(plane);

			box = new Box(PxTransform(PxVec3(.0f,10.f,.0f)));
			box->Color(color_palette[0]);
			Add(box);

			capsule = new Capsule(PxTransform(PxVec3(.0f, .0f, 5.f)), PxVec2(.5f,.5f));
			capsule->Color(color_palette[2]);
			Add(capsule);

			compound = new CompoundObject(PxTransform(PxVec3(5.0f, 10.f, .0f)));
				compound->CreateShape(PxCapsuleGeometry(PxReal(1.f), PxReal(2.f)), PxReal(0.01f));
				compound->CreateShape(PxCapsuleGeometry(PxReal(1.f), PxReal(2.f)), PxReal(0.01f));
				compound->CreateShape(PxCapsuleGeometry(PxReal(1.f), PxReal(2.f)), PxReal(0.01f));
				compound->CreateShape(PxCapsuleGeometry(PxReal(1.f), PxReal(2.f)), PxReal(0.01f));
				for (int i = 0; i < 4; i++) {
					compound->GetShape(i)->setLocalPose(PxTransform(PxVec3(2.0f-((i+1) % 2), .5f, .0f), PxQuat(45 + (i * 90), PxVec3(0.0f, 1.0f, 0.0f))));
				}
			Add(compound);


			// Create and store a set of 20 boxes within an array.
			for (int i = 0; i < 20; i+=1) {
				box2 = new Box(PxTransform(PxVec3(1.5f, .5f, .0f), PxQuat(45+(i*2), PxVec3(0.0f, 1.0f, 0.0f))));
				box2->Get()->is<PxRigidBody>()->setRigidBodyFlag(PxRigidBodyFlag::eKINEMATIC, true);
				PxTransform pose = ((PxRigidBody*)box2->Get())->getGlobalPose();
				box2->Get()->is<PxRigidBody>()->setGlobalPose(pose * PxTransform(PxQuat(45, PxVec3(0.0f, 0.0f, 1.0f))));
				Add(box2);
				boxArray[i] = box2;
			}
		}

		//Custom update function
		virtual void CustomUpdate() 
		{
			PxRigidDynamic* px_actor = (PxRigidDynamic*)box->Get();
			PxTransform position = px_actor->getGlobalPose();

			px_actor->setGlobalPose(position * PxTransform(PxQuat(14, PxVec3(0.0f, 1.0f, 0.0f))));


			PxTransform currentPosition;
			for (Box* boxobj : boxArray) {
				boxobj->Color(PxVec3(255.f / 255.f, 140.f / 255.f, 54.f/ 255.f));
				currentPosition = boxobj->Get()->is<PxRigidDynamic>()->getGlobalPose();
				boxobj->Get()->is<PxRigidDynamic>()->setGlobalPose(currentPosition * PxTransform(PxQuat(14, PxVec3(0.0f, 1.0f, 0.0f))));
			}
		}
	};
}
