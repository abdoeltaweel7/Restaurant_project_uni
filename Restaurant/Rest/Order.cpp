#include "Order.h"

Order::Order(int id, ORD_TYPE r_Type)
	: ID((id > 0 && id < 1000) ? id : 0),
	  type(r_Type),
	  status(WAIT),
	  Size(1),
	  OriginalSize(1),
	  Distance(0),
	  totalMoney(0.0),
	  ArrTime(0),
	  ServTime(0),
	  FinishTime(0),
	  WaitTime(0),
	  servedSoFar(0),
	  deadline(0),
	  wasAutoPromoted(false)
{
}

Order::~Order()
{
}

int Order::GetID() const
{
	return ID;
}

ORD_TYPE Order::GetType() const
{
	return type;
}

void Order::SetDistance(int d)
{
	Distance = (d > 0) ? d : 0;
}

int Order::GetDistance() const
{
	return Distance;
}

void Order::setStatus(ORD_STATUS s)
{
	status = s;
}

ORD_STATUS Order::getStatus() const
{
	return status;
}

void Order::SetSize(int s)
{ 
	Size = (s > 0) ? s : 1; 
	OriginalSize = Size; 
	CalculateDeadline();
}

int Order::GetSize() const 
{ 
	return Size; 
}

void Order::setTotalMoney(double m)
{ 
	totalMoney = m; 
	CalculateDeadline();
}

double Order::getTotalMoney() const 
{ 
	return totalMoney; 
}

void Order::SetArrTime(int at)
{ 
	ArrTime = at; 
	CalculateDeadline();
}

int Order::GetArrTime() const 
{ 
	return ArrTime; 
}

void Order::SetServTime(int st) 
{ 
	ServTime = st; 
}

int Order::GetServTime() const 
{ 
	return ServTime; 
}

void Order::SetFinishTime(int ft) 
{ 
	FinishTime = ft; 
}

int Order::GetFinishTime() const 
{ 
	return FinishTime; 
}

void Order::setType(ORD_TYPE t) 
{ 
	type = t; 
}

void Order::SetWaitTime(int wt) 
{ 
	WaitTime = wt; 
}

int Order::GetWaitTime() const 
{ 
	return WaitTime; 
}

int Order::GetServedSoFar() const 
{ 
	return servedSoFar; 
}

void Order::SetServedSoFar(int s) 
{ 
	servedSoFar = s; 
	Size = OriginalSize - servedSoFar; 
	if (Size < 0) 
		Size = 0; 
}

void Order::AddServed(int d)
{ 
	servedSoFar += d; 
	if (servedSoFar > OriginalSize) 
		servedSoFar = OriginalSize; 
	Size = OriginalSize - servedSoFar; 
	if (Size < 0) 
		Size = 0; 
}

int Order::GetOriginalSize() const 
{ 
	return OriginalSize; 
}

int Order::GetRemainingSize() const 
{ 
	return Size; 
}

void Order::CalculateDeadline()
{
	deadline = ArrTime + Size + static_cast<int>(totalMoney / 50.0);
	if (deadline < ArrTime + Size) 
		deadline = ArrTime + Size;
}

int Order::GetDeadline() const 
{ 
	return deadline; 
}

bool Order::IsLate() const
{
	return FinishTime > deadline;
}

void Order::SetAutoPromoted(bool ap) 
{ 
	wasAutoPromoted = ap; 
}

bool Order::WasAutoPromoted() const 
{ 
	return wasAutoPromoted; 
}

double Order::CalculatePriority(int currentTS) const
{
	double priority = totalMoney * 1.0 + (currentTS - ArrTime) * 0.5 - Size * 0.2;
	return priority;
}


