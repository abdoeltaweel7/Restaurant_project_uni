#include "Cook.h"
#include <cstdlib>

Cook::Cook()
	: ID(0),
	  type(TYPE_NRM),
	  baseSpeed(1),
	  curSpeed(1),
	  ordersSinceBreak(0),
	  ordersBeforeBreak(0),
	  breakDuration(0),
	  breakEndTime(0),
	  injuryEndTime(0),
	  status(COOK_AVAIL),
	  busyTime(0),
	  idleTime(0),
	  breakTime(0),
	  injuryTime(0),
	  handledNormal(0),
	  handledVegan(0),
	  handledVIP(0),
	  skippedBreaks(0),
	  injuryChance(0.02)
{
}

Cook::~Cook()
{
}

int Cook::GetID() const 
{ 
	return ID; 
}

ORD_TYPE Cook::GetType() const 
{ 
	return type; 
}

void Cook::setID(int id) 
{ 
	ID = id; 
}

void Cook::setType(ORD_TYPE t) 
{ 
	type = t; 
}

void Cook::setBaseSpeed(int s) 
{ 
	baseSpeed = s; 
	curSpeed = s; 
}

int Cook::GetBaseSpeed() const 
{ 
	return baseSpeed; 
}

void Cook::setCurSpeed(int s) 
{ 
	curSpeed = s; 
}

int Cook::GetSpeed() const 
{ 
	return curSpeed; 
}

void Cook::setOrdersBeforeBreak(int n) 
{ 
	ordersBeforeBreak = n; 
}

int Cook::GetOrdersBeforeBreak() const 
{ 
	return ordersBeforeBreak; 
}

void Cook::setBreakDuration(int d) 
{ 
	breakDuration = d; 
}

int Cook::GetBreakDuration() const 
{ 
	return breakDuration; 
}

int Cook::GetOrdersSinceBreak() const 
{ 
	return ordersSinceBreak; 
}

void Cook::IncrementOrdersSinceBreak() 
{ 
	ordersSinceBreak++; 
}

void Cook::ResetOrdersSinceBreak() 
{ 
	ordersSinceBreak = 0; 
}

void Cook::StartBreak(int currentTS)
{ 
	status = COOK_BREAK; 
	breakEndTime = currentTS + breakDuration;
}

void Cook::EndBreak()
{ 
	status = COOK_AVAIL; 
	ResetOrdersSinceBreak(); 
	curSpeed = baseSpeed;
	skippedBreaks = 0;
	injuryChance = 0.02;
}

int Cook::GetBreakEndTime() const 
{ 
	return breakEndTime; 
}

void Cook::StartInjury(int currentTS, int duration)
{
	status = COOK_INJURED;
	injuryEndTime = currentTS + duration;
}

void Cook::EndInjury()
{
	status = COOK_AVAIL;
	curSpeed = baseSpeed / 2;
	if (curSpeed < 1) 
		curSpeed = 1;
}

int Cook::GetInjuryEndTime() const 
{ 
	return injuryEndTime; 
}

COOK_STATUS Cook::GetStatus() const 
{ 
	return status; 
}

void Cook::SetStatus(COOK_STATUS st) 
{ 
	status = st; 
}

void Cook::ApplyFatigue()
{
	double s = curSpeed * 0.95;
	int ns = static_cast<int>(s);
	if (ns < 1) 
		ns = 1;
	curSpeed = ns;
}

void Cook::ApplyOvertimePenalty()
{
	skippedBreaks++;
	double s = curSpeed * 0.90;
	int ns = static_cast<int>(s);
	if (ns < 1) 
		ns = 1;
	curSpeed = ns;
	injuryChance += 0.05;
}

bool Cook::NeedsBreak() const
{
	return ordersBeforeBreak > 0 && ordersSinceBreak >= ordersBeforeBreak;
}

bool Cook::CheckForInjury()
{
	double r = static_cast<double>(rand()) / RAND_MAX;
	return r < injuryChance;
}

void Cook::IncrementInjuryChance()
{
	injuryChance += 0.01;
}

void Cook::AddBusyTime(int t) 
{ 
	busyTime += t; 
}

void Cook::AddIdleTime(int t) 
{ 
	idleTime += t; 
}

void Cook::AddBreakTime(int t) 
{ 
	breakTime += t; 
}

void Cook::AddInjuryTime(int t) 
{ 
	injuryTime += t; 
}

int Cook::GetBusyTime() const 
{ 
	return busyTime; 
}

int Cook::GetIdleTime() const 
{ 
	return idleTime; 
}

int Cook::GetBreakTime() const 
{ 
	return breakTime; 
}

int Cook::GetInjuryTime() const 
{ 
	return injuryTime; 
}

int Cook::GetHandledNormal() const 
{ 
	return handledNormal; 
}

int Cook::GetHandledVegan() const 
{ 
	return handledVegan; 
}

int Cook::GetHandledVIP() const 
{ 
	return handledVIP; 
}

void Cook::IncHandledCount(ORD_TYPE ot)
{
	switch (ot) 
	{
	case TYPE_NRM: 
		handledNormal++; 
		break;
	case TYPE_VGAN: 
		handledVegan++; 
		break;
	case TYPE_VIP: 
		handledVIP++; 
		break;
	default: 
		break;
	}
}

double Cook::GetUtilization() const
{
	int total = busyTime + idleTime + breakTime + injuryTime;
	if (total == 0) 
		return 0.0;
	return static_cast<double>(busyTime) / total * 100.0;
}


