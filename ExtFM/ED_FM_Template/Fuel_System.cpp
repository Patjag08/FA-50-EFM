#include "Fuel_System.h"

//=========================================================================//
//
//		FILE NAME	: FuelSystem.cpp
//		AUTHOR		: Joshua Nelson & Paul Stich
//		Copyright	: Joshua Nelson & Paul Stich
//		DATE		: August 2021
//
//		DESCRIPTION	: Simulation of the Fuelsystem. 
//					  
//					  
//================================ Includes ===============================//
//=========================================================================//


Fuelsystem::Fuelsystem
(
	State& state,
	Input& input,
	Engine& engine

) :
	m_state(state),
	m_input(input),
	m_engine(engine)


	//jetzt Tables wenn nötig
	//und: DER LETZTE EINTRAG DARF KEIN KOMMA HABEN!!!

{
	//Sülz und Bla....
}

void Fuelsystem::zeroInit()
{
	m_adjExtFuelQty = 0.0;
	m_adjIntFuelQty = 0.0;
	m_lowFuel = 0.0;
	m_bingoFuel = 0.0;

}

void Fuelsystem::coldInit()
{
	zeroInit();
}

void Fuelsystem::hotInit()
{
	zeroInit();
}

void Fuelsystem::airborneInit()
{
	zeroInit();
}

void Fuelsystem::drawFuel(double dm)
{

}

void Fuelsystem::addFuel(double dm)
{
	//If adding fuel add it to the internal tank.
	//------------------ALTE Formel----------------------------------------------
	//if ((dm > 0.0) && (m_fuel[INTERNAL_FRONT] < m_fuelCapacity[INTERNAL_FRONT]))
	//{
	//	dm = addFuelToTank(INTERNAL_FRONT, dm);
	//}
	//else if ((dm > 0.0) && (m_fuel[INTERNAL_FRONT] == m_fuelCapacity[INTERNAL_FRONT]))
	//{
	//	dm = addFuelToTank(INTERNAL_BACK, dm);
	//}
	//If removing fuel remove it from the internal tank.
	//if (dm < 0.0)
	//{
	//	dm = addFuelToTank(INTERNAL_FRONT, dm);
	//}
	//----------------------------------------------------------------------------

	if ((dm > 0.0) && (m_fuel[INTERNAL_BACK] < m_fuelCapacity[INTERNAL_BACK]))
	{
		dm = addFuelToTank(INTERNAL_BACK, dm);
	}
	else if ((dm > 0.0) && (m_fuel[INTERNAL_BACK] == m_fuelCapacity[INTERNAL_BACK]) && (m_fuel[INTERNAL_FRONT] < m_fuelCapacity[INTERNAL_FRONT]))
	{
		dm = addFuelToTank(INTERNAL_FRONT, dm);
	}
	//If removing fuel remove it from the internal tank.
	if (dm < 0.0)
	{
		dm = addFuelToTank(INTERNAL_FRONT, dm);
	}

}

void Fuelsystem::update(double dt)
{
	//The factor from the engine for transfer since all transfer relies on bleed,
	//either directly to pressurise the tank or to spin a turbopump.
	double rateFactor = CON_fexch;

	double dm = ((m_engine.getFuelFlow1() + m_engine.getFuelFlow2()) * 0.454 * 0.00028) * dt; //FuelFlowUpdate ist in lbs/h, hier aber kg/s gebraucht

	double enginePower = m_engine.getRPMNorm() > 0.40;

	//Draw from the Fuselage Tank to the engine, minimum usable fuel.
	if (m_fuel[INTERNAL_FRONT] > 15.0)
	{
		if (dm > 0.0)
			m_fuel[INTERNAL_FRONT] -= dm;

		m_hasFuel = true;
	}
	else
	{
		m_hasFuel = false;
	}

	m_engine.setHasFuel(m_hasFuel);

	double wingTransferRate = 4 * CON_fexch;
	wingTransferRate *= dt;

	transferFuel(INTERNAL_BACK, INTERNAL_FRONT, wingTransferRate);

	double externOutsideRRate = rateFactor * dt;
	double externCenterRate = rateFactor * dt;
	double externOutsideLRate = rateFactor * dt;

	double transferAmount = 0.0;

	transferAmount += m_fuelCapacity[LEFT_OUTSIDE] > 15.0 ? externOutsideLRate : 0.0;
	transferAmount += m_fuelCapacity[CENTER_LINE] > 15.0 ? externCenterRate : 0.0;
	transferAmount += m_fuelCapacity[RIGHT_OUTSIDE] > 15.0 ? externOutsideRRate : 0.0;

		if (transferAmount <= m_fuelCapacity[INTERNAL_BACK] - m_fuel[INTERNAL_BACK])
		{
			transferFuel(LEFT_OUTSIDE, INTERNAL_BACK, externOutsideLRate);
			transferFuel(CENTER_LINE, INTERNAL_BACK, externCenterRate);
			transferFuel(RIGHT_OUTSIDE, INTERNAL_BACK, externOutsideRRate);
		}
		else
		{
			//No Transfer here...just wait for the next frame...
		}

		//printf("Fuel in INT_BACK %f\n", m_fuel[INTERNAL_BACK]);
		//printf("Fuel in INT_Front %f\n", m_fuel[INTERNAL_FRONT]);
		//printf("Capacity INT_Front %f\n", m_fuelCapacity[INTERNAL_FRONT]);
		//printf("Capacity INT_BACK %f\n", m_fuelCapacity[INTERNAL_BACK]);
}



	