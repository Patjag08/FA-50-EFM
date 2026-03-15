#include "ElectricSystem.h"

ElectricSystem::ElectricSystem
(
	State& state,
	Input& input
	

) :
	m_state(state),
	m_input(input)

{
	//Tra-LaLa
}

void ElectricSystem::zeroInit()
{
	m_hasACpower = 0.0;
	m_hasDCpower = 0.0;
	m_hasBATpower = 0.0;
	m_batTimer = 0.0;
	m_compressorIntegrity = 0.0;
	m_turbineIntegrity = 0.0;
	m_engineRPM1 = 0.0;
	m_engineRPM2 = 0.0;
	
	//----EFM Helper-----
	m_groundPower = 0.0;
	m_generatorRightON = 0.0;
	m_generatorLeftON = 0.0;
}

void ElectricSystem::coldInit()
{
	zeroInit();
}

void ElectricSystem::hotInit()
{
	zeroInit();
}

void ElectricSystem::airborneInit()
{
	zeroInit();
}

void ElectricSystem::electricSystemUpdate(double dt)
{
	bool BattCounter = false;
	bool GeneratorOn = false;

	if (m_input.getLeftGenerator() == 1.0)
	{
		m_generatorLeftON = 1.0;
	}
	else
	{
		m_generatorLeftON = 0.0;
	}

	if (m_input.getRightGenerator() == 1.0)
	{
		m_generatorRightON = 1.0;
	}
	else
	{
		m_generatorRightON = 0.0;
	}

	if ((m_generatorLeftON == 1.0) || (m_generatorRightON == 1.0))
	{
		GeneratorOn = true;
	}
	else
	{
		GeneratorOn = false;
	}

	if ((((m_engineRPM1 > 0.35) || (m_engineRPM2 > 0.35)) && (GeneratorOn == true) && (m_compressorIntegrity > 0.25)) || (m_input.getGroundPower() == 1.0))
	{
		m_hasACpower = 1.0;
	}
	else if (((m_engineRPM1 <= 0.35) && (m_engineRPM2 <= 0.35)) || (m_compressorIntegrity <= 0.25) || (GeneratorOn == false))
	{
		m_hasACpower = 0.0;
	}

	if ((((m_engineRPM1 > 0.35) || (m_engineRPM2 > 0.35)) && (GeneratorOn == true) && (m_turbineIntegrity > 0.20)) || (m_input.getGroundPower() == 1.0))
	{
		m_hasDCpower = 1.0;
	}
	else if (((m_engineRPM1 <= 0.35) && (m_engineRPM2 <= 0.35)) || (m_turbineIntegrity <= 0.20) || (GeneratorOn == false))
	{
		m_hasDCpower = 0.0;
	}

	//Batterie-Life is 100000 calculate frames...
	if ((m_hasDCpower == 0.0) || (m_hasACpower == 0.0))
	{
		BattCounter = true;
	}

	if ((BattCounter == true) && (m_batTimer <= 100000.0))
	{
		m_hasBATpower = 1.0;
	}

	if ((BattCounter == true) && ((m_batTimer != 0.0) && (m_batTimer < 100000.0)))
	{
		m_batTimer++;
	}
	else if ((BattCounter == true) && (m_batTimer == 100000.0))
	{
		m_hasBATpower = 0.0;
	}

	if (((m_hasDCpower == 1.0) || (m_hasACpower == 1.0)) && (BattCounter == true))
	{
		BattCounter = false;
	}

	if ((BattCounter == false) && (m_batTimer >= 1.0) && ((m_hasDCpower == 1.0) || (m_hasACpower == 1.0)))
	{
		m_batTimer = m_batTimer - 1.0;
	}

	//printf("DC Power %f\n", m_hasDCpower);
	//printf("AC Power %f\n", m_hasACpower);
	//printf("BAT Power %f\n", m_hasBATpower);
	//printf("....... \n");
	//printf("ES Generator Left ON %f\n", m_generatorLeftON);
	//printf("INP Left Gen ON %f\n", m_input.getLeftGenerator());
	//printf("ES Generator Right ON %f\n", m_generatorRightON);
	//printf("INP Right Gen ON %f\n", m_input.getRightGenerator());
}

void ElectricSystem::engineAndAirframeValues(double enginepower1, double enginepower2, double compressor, double turbine)
{
	m_engineRPM1 = enginepower1;
	m_engineRPM2 = enginepower2;
	m_compressorIntegrity = compressor;
	m_turbineIntegrity = turbine;

}