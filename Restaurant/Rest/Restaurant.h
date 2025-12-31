#ifndef __RESTAURANT_H_
#define __RESTAURANT_H_

#include "..\Defs.h"
#include "..\CMUgraphicsLib\CMUgraphics.h"
#include "..\GUI\GUI.h"
#include "..\Generic_DS\Queue.h"
#include "..\Generic_DS\LinkedList.h"
#include "..\Generic_DS\CookPriorityQueue.h"
#include "..\Events\Event.h"
#include "..\Generic_DS\PriorityQueue.h"
#include "Order.h"
#include <fstream>
#include <string>
using namespace std;

struct OrderResult 
{
	int FT;
	int ID;
	int AT;
	int WT;
	int ST;
};

struct InService 
{
	Cook* cook;
	Order* order;
	int finishTS;
	int startTS;
};

class Restaurant  
{	
private:
	GUI *pGUI;
	Queue<Event*> EventsQueue;

	int AutoP;
	int CurrentTimeStep;
	
	LinkedList<Cook*> AllCooks;
	
	CookPriorityQueue AvailableNormal;
	CookPriorityQueue AvailableVegan;
	CookPriorityQueue AvailableVIP;
	CookPriorityQueue AvailableFrozen;
	CookPriorityQueue AvailableCatering;
	
	Queue<Order*> WaitingNormal;
	Queue<Order*> WaitingVegan;
	Queue<Order*> WaitingFrozen;
	Queue<Order*> WaitingCatering;
	PriorityQueue WaitingVIP;

	LinkedList<InService*> InServiceList;

	Queue<Order*> FinishedOrders;
	LinkedList<OrderResult*> Results;
	
	int BO, BN, BG, BV, BF, BC;
	LinkedList<Order*> Phase1InService;
	
	int totalNormalOrders;
	int totalVeganOrders;
	int totalVIPOrders;
	int totalFrozenOrders;
	int totalCateringOrders;
	int autoPromotedCount;
	int lateOrdersCount;

	LinkedList<Cook*> BreakingCooks;
	LinkedList<Cook*> InjuredCooks;
	
	string inputFileName;

public:
	
	Restaurant();
	~Restaurant();
	
	void ExecuteEvents(int TimeStep);
	void RunSimulation();
	
	void AddWaitingNormal(Order* p);
	void AddWaitingVegan(Order* p);
	void AddWaitingVIP(Order* p);
	void AddWaitingFrozen(Order* p);
	void AddWaitingCatering(Order* p);

	void LoadInputFile();
	void Phase1Simulation(PROG_MODE mode);
	void Phase1SimpleSimulation(PROG_MODE mode);
	void Phase2Simulation(PROG_MODE mode);
	void PrepareDrawingList();
	void AssignCookToOrder(Cook* ck, Order* ord, int TS);
	bool TryAssignWaitingOrders(int TS);
	
	Cook* GetAvailableCookForVIP();
	Cook* GetAvailableCookForVegan();
	Cook* GetAvailableCookForNormal();
	Cook* GetAvailableCookForFrozen();
	Cook* GetAvailableCookForCatering();
	
	bool TryPreemptForVIP(Order* vipOrder, int TS);
	void ReturnCookToAvailable(Cook* ck);
	
	void ProcessBreaksAndInjuries(int TS);
	void CheckAutoPromotion(int TS);
	void FinishCompletedOrders(int TS);
	void UpdateCookStats(int TS);
	
	void PromoteNormalOrder(int orderID, double extraMoney);

	void FillDrawingList();
	void CancelNormalOrder(int ID);
	
	void WriteOutputFile();
	void SortResults();
};

#endif