#include <Stulu.h>
#include "Core.h"
#include "Component/FreeCamera.h"

class APP_API ProjectLayer : public Stulu::SceneLayer {
public:
    virtual bool Initlize(Stulu::Scene* scene) override {
        return true;
    }

};

class APP_API MyProject : public Stulu::Module {
public:
    MyProject()
        : Module("My/Project") {}

	virtual void onAttach() override {
        Stulu::EventCaller::RegisterLayer<ProjectLayer>();
        Stulu::Component::Register<FreeCamera>("FreeCameraComponent", "FreeCameraComponent");
	}
	virtual void onUpdate(Stulu::Timestep ts) override {
		
	}
	virtual void onEvent(Stulu::Event& e) override {
		
	}
};

ST_EXPORT_MODULE(MyProject)
