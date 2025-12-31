#ifndef __ORDER_H_
#define __ORDER_H_

#include "..\Defs.h"

class Order
{

protected:
	int ID;
	int Size; // original or remaining size
	int OriginalSize;
	ORD_TYPE type;
	ORD_STATUS status;
	int Distance;
	double totalMoney;
	int ArrTime, ServTime, FinishTime, WaitTime;
	int servedSoFar;
	int deadline;
	bool wasAutoPromoted;

public:
	Order(int ID, ORD_TYPE r_Type);
	virtual ~Order();

	int GetID() const;
	ORD_TYPE GetType() const;

	void SetDistance(int d);
	int GetDistance() const;

	void setStatus(ORD_STATUS s);
	ORD_STATUS getStatus() const;
	void SetSize(int s);
	int GetSize() const;
	void setTotalMoney(double m);
	double getTotalMoney() const;
	void SetArrTime(int at);
	int GetArrTime() const;
	void SetServTime(int st);
	int GetServTime() const;
	void SetFinishTime(int ft);
	int GetFinishTime() const;
	void setType(ORD_TYPE t);
	
	void SetWaitTime(int wt);
	int GetWaitTime() const;

	int GetServedSoFar() const;
	void SetServedSoFar(int s);
	void AddServed(int d);
	int GetOriginalSize() const;
	int GetRemainingSize() const;
	
	void CalculateDeadline();
	int GetDeadline() const;
	bool IsLate() const;
	
	void SetAutoPromoted(bool ap);
	bool WasAutoPromoted() const;
	
	double CalculatePriority(int currentTS) const;
};

#endif