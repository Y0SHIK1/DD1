#pragma once
using namespace System;

class IEntidad {
public:
	virtual String^ mensajeDestruccion() const = 0;
	virtual ~IEntidad() {}
};
