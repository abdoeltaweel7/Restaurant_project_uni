#pragma once

#include "..\Defs.h"

class Cook
{
	int ID;
	ORD_TYPE type;
	int baseSpeed;
	int curSpeed;

	int ordersSinceBreak;
	int ordersBeforeBreak;
	int breakDuration;
	int breakEndTime;
	int injuryEndTime;
	COOK_STATUS status;

	int busyTime;
	int idleTime;
	int breakTime;
	int injuryTime;
	int handledNormal;
	int handledVegan;
	int handledVIP;
	
	int skippedBreaks;
	double injuryChance;

public:
	Cook();
	virtual ~Cook();
	int GetID() const;
	ORD_TYPE GetType() const;
	void setID(int);
	void setType(ORD_TYPE);
	
	void setBaseSpeed(int s);
	int GetBaseSpeed() const;
	void setCurSpeed(int s);
	int GetSpeed() const;

	void setOrdersBeforeBreak(int n);
	int GetOrdersBeforeBreak() const;
	void setBreakDuration(int d);
	int GetBreakDuration() const;
	int GetOrdersSinceBreak() const;
	void IncrementOrdersSinceBreak();
	void ResetOrdersSinceBreak();
	
	void StartBreak(int currentTS);
	void EndBreak();
	int GetBreakEndTime() const;
	
	void StartInjury(int currentTS, int duration);
	void EndInjury();
	int GetInjuryEndTime() const;
	
	COOK_STATUS GetStatus() const;
	void SetStatus(COOK_STATUS st);

	void ApplyFatigue();
	void ApplyOvertimePenalty();
	
	bool NeedsBreak() const;
	bool CheckForInjury();
	void IncrementInjuryChance();

	void AddBusyTime(int t);
	void AddIdleTime(int t);
	void AddBreakTime(int t);
	void AddInjuryTime(int t);

	int GetBusyTime() const;
	int GetIdleTime() const;
	int GetBreakTime() const;
	int GetInjuryTime() const;
	int GetHandledNormal() const;
	int GetHandledVegan() const;
	int GetHandledVIP() const;

	void IncHandledCount(ORD_TYPE ot);
	double GetUtilization() const;
};



