#pragma once
#include <Stulu.h>
#include <Stulu/Runtime/RuntimeSettings.h>

class RuntimeApp : public Stulu::Application {
public:
	RuntimeApp(const Stulu::RuntimeSettings& settings);
	virtual ~RuntimeApp() = default;
};
