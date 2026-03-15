#pragma once
#include <stdio.h>
#include "Table.h"
#include "Vec3.h"
#include "State.h"
#include "Input.h"
#include "AeroData_1.h"
#include "Maths.h"
#include "BaseComponent.h"
#include "Units.h"

class ElectricSystem
{
public:

	ElectricSystem(State& state, Input& input);

	//Initialization
	virtual void zeroInit();
	virtual void coldInit();
	virtual void hotInit();
	virtual void airborneInit();

	void electricSystemUpdate(double dt);
	void engineAndAirframeValues(double enginepower1, double enginepower2, double compressor, double turbine);

	inline double getACpower();
	inline double getDCpower();
	inline double getBATpower();

private:
	State& m_state;
	Input& m_input;

	//-----------Electric System Variables-----------------------
	double m_hasACpower = 0.0;
	double m_hasDCpower = 0.0;
	double m_hasBATpower = 0.0;
	double m_batTimer = 0.0;

	double m_compressorIntegrity = 0.0;
	double m_turbineIntegrity = 0.0;
	double m_engineRPM1 = 0.0;
	double m_engineRPM2 = 0.0;

	double m_groundPower = 0.0;
	double m_generatorRightON = 0.0;
	double m_generatorLeftON = 0.0;

};

double ElectricSystem::getACpower()
{
	return m_hasACpower;
}

double ElectricSystem::getDCpower()
{
	return m_hasDCpower;
}

double ElectricSystem::getBATpower()
{
	return m_hasBATpower;
}