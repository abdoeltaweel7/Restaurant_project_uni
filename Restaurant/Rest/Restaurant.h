
#ifndef _RESTAURANT_H
#define _RESTAURANT_H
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
	GUI* pGUI;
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

	
	
	void Phase1Simulation(PROG_MODE mode);
	void Phase1SimpleSimulation(PROG_MODE mode);
	// ============ AHMED ============
	Restaurant();
	~Restaurant();
	void ExecuteEvents(int TimeStep);          // Ahmed
	void RunSimulation();                      // Ahmed

	void Phase2Simulation(PROG_MODE mode);     // Ahmed

	void LoadInputFile();    // Ahmed
	void WriteOutputFile();  // Ahmed
	void PrepareDrawingList(); // Ahmed
	void SortResults();      // Ahmed
	// ===============================


	// ============ ABDO =============
	void AddWaitingNormal(Order* p);    // Abdo
	void AddWaitingVegan(Order* p);     // Abdo
	void AddWaitingVIP(Order* p);       // Abdo
	void AddWaitingFrozen(Order* p);    // Abdo
	void AddWaitingCatering(Order* p);  // Abdo

	void AssignCookToOrder(Cook* ck, Order* ord, int TS); // Abdo
	bool TryAssignWaitingOrders(int TS);                  // Abdo
	bool TryPreemptForVIP(Order* vipOrder, int TS);       // Abdo
	void FinishCompletedOrders(int TS);                   // Abdo

	void PromoteNormalOrder(int orderID, double extraMoney); // Abdo
	void CancelNormalOrder(int ID);                          // Abdo
	// ===============================


	// ============ RAMA =============
	Cook* GetAvailableCookForVIP();      // Ramadan
	Cook* GetAvailableCookForVegan();    // Ramadan
	Cook* GetAvailableCookForNormal();   // Ramadan	
	Cook* GetAvailableCookForFrozen();   // Ramadan
	Cook* GetAvailableCookForCatering(); // Ramadan

	void ReturnCookToAvailable(Cook* ck);      // Ramadan
	void ProcessBreaksAndInjuries(int TS);     // Ramadan
	void CheckAutoPromotion(int TS);           // Ramadan	
	void UpdateCookStats(int TS);              // Ramadan

	void FillDrawingList(); // Ramadan
	// ===============================
};

#endif