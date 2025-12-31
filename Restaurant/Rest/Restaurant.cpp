#include <cstdlib>
#include <ctime>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

#include "Restaurant.h"
#include "..\Events\ArrivalEvent.h"
#include "..\Events\CancellationEvent.h"
#include "..\Events\PromotionEvent.h"

Restaurant::Restaurant() 
	: pGUI(nullptr),
	  AutoP(0),
	  CurrentTimeStep(1),
	  BO(0), BN(0), BG(0), BV(0), BF(0), BC(0),
	  totalNormalOrders(0),
	  totalVeganOrders(0),
	  totalVIPOrders(0),
	  totalFrozenOrders(0),
	  totalCateringOrders(0),
	  autoPromotedCount(0),
	  lateOrdersCount(0)
{
	srand(static_cast<unsigned>(time(nullptr)));
}

void Restaurant::RunSimulation() //Ahmed
{
	pGUI = new GUI;
	PROG_MODE mode = pGUI->getGUIMode();
	LoadInputFile();
	Phase2Simulation(mode);
}

void Restaurant::ExecuteEvents(int CurrentTimeStep) // Ahmed
{
	Event *pE;
	while (EventsQueue.peekFront(pE))
	{
		if (pE->getEventTime() > CurrentTimeStep)
			return;

		pE->Execute(this);
		EventsQueue.dequeue(pE);
		delete pE;
	}
}

Restaurant::~Restaurant() // Ahmed
{
	if (pGUI)
		delete pGUI;
	
	int cnt;
	Cook** cooks = AllCooks.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		delete cooks[i];
	delete[] cooks;
	
	Order** orders = FinishedOrders.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		delete orders[i];
	delete[] orders;
	
	OrderResult** res = Results.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		delete res[i];
	delete[] res;
	
	InService** isv = InServiceList.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		delete isv[i];
	delete[] isv;
}

void Restaurant::FillDrawingList()// Ahmed
{
}

void Restaurant::LoadInputFile() // Ahmed
{
	pGUI->PrintMessage("Enter input file name (without .txt): ");
	inputFileName = pGUI->GetString();
	string fname = inputFileName + ".txt";

	ifstream file(fname);
	if (!file.is_open()) 
	{
		pGUI->PrintMessage("File not found!");
		return;
	}

	int N, G, V, F, C;
	file >> N >> G >> V;
	
	F = 0; C = 0;
	
	int SN, SG, SV, SF, SC;
	file >> SN >> SG >> SV;
	SF = SN; SC = SN;
	
	file >> BO >> BN >> BG >> BV;
	BF = BN; BC = BN;
	
	file >> AutoP;
	int EV;
	file >> EV;

	int cookID = 1;
	
	for (int i = 0; i < N; i++) 
	{
		Cook* c = new Cook();
		c->setID(cookID++);
		c->setType(TYPE_NRM);
		int varSpeed = SN + (rand() % 3) - 1;
		if (varSpeed < 1) varSpeed = 1;
		c->setBaseSpeed(varSpeed);
		c->setOrdersBeforeBreak(BO);
		int varBreak = BN + (rand() % 3) - 1;
		if (varBreak < 1) varBreak = 1;
		c->setBreakDuration(varBreak);
		AvailableNormal.enqueue(c);
		AllCooks.InsertEnd(c);
	}
	
	for (int i = 0; i < G; i++) 
	{
		Cook* c = new Cook();
		c->setID(cookID++);
		c->setType(TYPE_VGAN);
		int varSpeed = SG + (rand() % 3) - 1;
		if (varSpeed < 1) varSpeed = 1;
		c->setBaseSpeed(varSpeed);
		c->setOrdersBeforeBreak(BO);
		int varBreak = BG + (rand() % 3) - 1;
		if (varBreak < 1) varBreak = 1;
		c->setBreakDuration(varBreak);
		AvailableVegan.enqueue(c);
		AllCooks.InsertEnd(c);
	}
	
	for (int i = 0; i < V; i++) 
	{
		Cook* c = new Cook();
		c->setID(cookID++);
		c->setType(TYPE_VIP);
		int varSpeed = SV + (rand() % 3) - 1;
		if (varSpeed < 1) varSpeed = 1;
		c->setBaseSpeed(varSpeed);
		c->setOrdersBeforeBreak(BO);
		int varBreak = BV + (rand() % 3) - 1;
		if (varBreak < 1) varBreak = 1;
		c->setBreakDuration(varBreak);
		AvailableVIP.enqueue(c);
		AllCooks.InsertEnd(c);
	}

	for (int i = 0; i < EV; i++) 
	{
		char etype;
		file >> etype;
		if (etype == 'R') 
		{
			char typc; 
			int ts, id, size; 
			double mony;
			file >> typc >> ts >> id >> size >> mony;
			ORD_TYPE typ;
			if (typc == 'N') typ = TYPE_NRM;
			else if (typc == 'G') typ = TYPE_VGAN;
			else if (typc == 'V') typ = TYPE_VIP;
			else if (typc == 'F') typ = TYPE_FROZEN;
			else if (typc == 'C') typ = TYPE_CATERING;
			else typ = TYPE_NRM;
			EventsQueue.enqueue(new ArrivalEvent(ts, id, typ, size, mony));
		}
		else if (etype == 'X') 
		{
			int ts, id;
			file >> ts >> id;
			EventsQueue.enqueue(new CancellationEvent(ts, id));
		}
		else if (etype == 'P') 
		{
			int ts, id; 
			double extra;
			file >> ts >> id >> extra;
			EventsQueue.enqueue(new PromotionEvent(ts, id, extra));
		}
	}
	file.close();
}

void Restaurant::AddWaitingNormal(Order* p) //ABDO
{ 
	WaitingNormal.enqueue(p); 
	totalNormalOrders++;
}

void Restaurant::AddWaitingVegan(Order* p) //ABDO
{ 
	WaitingVegan.enqueue(p); 
	totalVeganOrders++;
}

void Restaurant::AddWaitingVIP(Order* p) //ABDO
{ 
	WaitingVIP.enqueue(p); 
	totalVIPOrders++;
}

void Restaurant::AddWaitingFrozen(Order* p) //ABDO
{ 
	WaitingFrozen.enqueue(p); 
	totalFrozenOrders++;
}

void Restaurant::AddWaitingCatering(Order* p) //ABDO
{ 
	WaitingCatering.enqueue(p); 
	totalCateringOrders++;
}

void Restaurant::AssignCookToOrder(Cook* ck, Order* ord, int TS) //ABDO
{
	ord->setStatus(SRV);
	ord->SetServTime(TS);
	ord->SetWaitTime(TS - ord->GetArrTime());

	int neededSteps = (ord->GetRemainingSize() + ck->GetSpeed() - 1) / ck->GetSpeed();
	if (neededSteps < 1)
		neededSteps = 1;
	int fin = TS + neededSteps;
	ord->SetFinishTime(fin);

	ck->SetStatus(COOK_BUSY);
	ck->IncrementOrdersSinceBreak();
	ck->IncHandledCount(ord->GetType());

	InService* isv = new InService();
	isv->cook = ck;
	isv->order = ord;
	isv->finishTS = fin;
	isv->startTS = TS;
	InServiceList.InsertEnd(isv);
}


bool Restaurant::TryPreemptForVIP(Order* vipOrder, int TS) //ABDO
{
	int bestIdx = -1;
	int minServed = 999999;

	int cnt;
	InService** arr = InServiceList.toArray(cnt);

	for (int i = 0; i < cnt; i++)
	{
		if (arr[i]->order->GetType() == TYPE_NRM)
		{
			int served = (TS - arr[i]->startTS) * arr[i]->cook->GetSpeed();
			if (served < minServed)
			{
				minServed = served;
				bestIdx = i;
			}
		}
	}

	if (bestIdx == -1)
	{
		delete[] arr;
		return false;
	}

	InService* preempted = arr[bestIdx];
	Cook* ck = preempted->cook;
	Order* nrmOrd = preempted->order;

	int elapsedTime = TS - preempted->startTS;
	int dishesDone = elapsedTime * ck->GetSpeed();
	nrmOrd->SetServedSoFar(nrmOrd->GetServedSoFar() + dishesDone);

	nrmOrd->setStatus(WAIT);
	WaitingNormal.enqueue(nrmOrd);

	InService* temp;
	InServiceList.DeleteAt(bestIdx, temp);
	delete temp;
	delete[] arr;

	AssignCookToOrder(ck, vipOrder, TS);

	return true;
}

bool Restaurant::TryAssignWaitingOrders(int TS)		//ABDO
{
	bool assignedAny = false;
	Cook* ck = nullptr;
	Order* o = nullptr;

	WaitingVIP.setCurrentTS(TS);
	WaitingVIP.reorderAll();

	while (!WaitingVIP.isEmpty())
	{
		WaitingVIP.peekFront(o);
		if (o->GetArrTime() >= TS)
			break;

		ck = GetAvailableCookForVIP();
		if (ck)
		{
			WaitingVIP.dequeue(o);
			AssignCookToOrder(ck, o, TS);
			assignedAny = true;
		}
		else
		{
			WaitingVIP.dequeue(o);
			if (TryPreemptForVIP(o, TS))
			{
				assignedAny = true;
			}
			else
			{
				WaitingVIP.enqueue(o);
				break;
			}
		}
	}

	while (!WaitingVegan.isEmpty())
	{
		Order* topVegan = nullptr;
		WaitingVegan.peekFront(topVegan);
		if (topVegan->GetArrTime() >= TS)
			break;

		ck = GetAvailableCookForVegan();
		if (!ck)
			break;

		WaitingVegan.dequeue(o);
		AssignCookToOrder(ck, o, TS);
		assignedAny = true;
	}

	while (!WaitingNormal.isEmpty())
	{
		Order* topNormal = nullptr;
		WaitingNormal.peekFront(topNormal);
		if (topNormal->GetArrTime() >= TS)
			break;

		ck = GetAvailableCookForNormal();
		if (!ck)
			break;

		WaitingNormal.dequeue(o);
		AssignCookToOrder(ck, o, TS);
		assignedAny = true;
	}

	while (!WaitingFrozen.isEmpty())
	{
		Order* topFrozen = nullptr;
		WaitingFrozen.peekFront(topFrozen);
		if (topFrozen->GetArrTime() >= TS)
			break;

		ck = GetAvailableCookForFrozen();
		if (!ck)
			break;

		WaitingFrozen.dequeue(o);
		AssignCookToOrder(ck, o, TS);
		assignedAny = true;
	}

	while (!WaitingCatering.isEmpty())
	{
		Order* topCatering = nullptr;
		WaitingCatering.peekFront(topCatering);
		if (topCatering->GetArrTime() >= TS)
			break;

		ck = GetAvailableCookForCatering();
		if (!ck)
			break;

		WaitingCatering.dequeue(o);
		AssignCookToOrder(ck, o, TS);
		assignedAny = true;
	}

	return assignedAny;
}

void Restaurant::FinishCompletedOrders(int TS)  //ABDO
{
	int cnt;
	InService** arr = InServiceList.toArray(cnt);

	for (int i = cnt - 1; i >= 0; i--)
	{
		if (arr[i]->finishTS <= TS)
		{
			Order* ord = arr[i]->order;
			Cook* ck = arr[i]->cook;

			ord->setStatus(DONE);
			ord->SetFinishTime(TS);

			int serviceTime = TS - ord->GetServTime();
			ck->AddBusyTime(serviceTime);
			ck->ApplyFatigue();

			if (ord->IsLate())
				lateOrdersCount++;

			OrderResult* res = new OrderResult();
			res->FT = ord->GetFinishTime();
			res->ID = ord->GetID();
			res->AT = ord->GetArrTime();
			res->WT = ord->GetWaitTime();
			res->ST = serviceTime;
			Results.InsertEnd(res);

			FinishedOrders.enqueue(ord);

			ck->SetStatus(COOK_AVAIL);

			if (ck->NeedsBreak())
			{
				int vipWaiting = WaitingVIP.getCount();
				if (vipWaiting > 5)
				{
					ck->ApplyOvertimePenalty();
					ReturnCookToAvailable(ck);
				}
				else
				{
					ck->StartBreak(TS);
					BreakingCooks.InsertEnd(ck);
				}
			}
			else
			{
				if (ck->CheckForInjury())
				{
					ck->StartInjury(TS, 5);
					InjuredCooks.InsertEnd(ck);
				}
				else
				{
					ReturnCookToAvailable(ck);
				}
			}

			InService* temp;
			InServiceList.DeleteAt(i, temp);
			delete temp;
		}
	}
	delete[] arr;
}
void Restaurant::PromoteNormalOrder(int orderID, double extraMoney) //ABDO
{
	Queue<Order*> tempQueue;
	Order* ord;
	bool found = false;

	while (WaitingNormal.dequeue(ord))
	{
		if (!found && ord->GetID() == orderID)
		{
			ord->setType(TYPE_VIP);
			ord->setTotalMoney(ord->getTotalMoney() + extraMoney);
			WaitingVIP.enqueue(ord);
			found = true;
			totalNormalOrders--;
			totalVIPOrders++;
		}
		else
		{
			tempQueue.enqueue(ord);
		}
	}

	while (tempQueue.dequeue(ord))
	{
		WaitingNormal.enqueue(ord);
	}
}
void Restaurant::CancelNormalOrder(int orderID)//ABDO
{
	int count = WaitingNormal.getCount();
	Queue<Order*> tempQueue;

	for (int i = 0; i < count; ++i)
	{
		Order* ord;
		WaitingNormal.dequeue(ord);
		if (ord->GetID() == orderID)
		{
			totalNormalOrders--;
			delete ord;
		}
		else
		{
			tempQueue.enqueue(ord);
		}
	}

	while (!tempQueue.isEmpty())
	{
		Order* ord;
		tempQueue.dequeue(ord);
		WaitingNormal.enqueue(ord);
	}
}

Cook* Restaurant::GetAvailableCookForVIP()  //ramadan
{
	Cook* ck = nullptr;
	if (AvailableVIP.dequeue(ck)) return ck;
	if (AvailableNormal.dequeue(ck)) return ck;
	if (AvailableVegan.dequeue(ck)) return ck;
	return nullptr;
}

Cook* Restaurant::GetAvailableCookForVegan()	//ramadan
{
	Cook* ck = nullptr;
	if (AvailableVegan.dequeue(ck)) return ck;
	return nullptr;
}

Cook* Restaurant::GetAvailableCookForNormal() //ramadan
{
	Cook* ck = nullptr;
	if (AvailableNormal.dequeue(ck)) return ck;
	if (AvailableVIP.dequeue(ck)) return ck;
	return nullptr;
}

Cook* Restaurant::GetAvailableCookForFrozen() //ramadan
{
	Cook* ck = nullptr;
	if (AvailableFrozen.dequeue(ck)) return ck;
	if (AvailableNormal.dequeue(ck)) return ck;
	return nullptr;
}

Cook* Restaurant::GetAvailableCookForCatering() //ramadan
{
	Cook* ck = nullptr;
	if (AvailableCatering.dequeue(ck)) return ck;
	if (AvailableNormal.dequeue(ck)) return ck;
	if (AvailableVIP.dequeue(ck)) return ck;
	return nullptr;
}

void Restaurant::ReturnCookToAvailable(Cook* ck) //ramadan
{
	ORD_TYPE ct = ck->GetType();
	switch (ct)
	{
	case TYPE_NRM: 
		AvailableNormal.enqueue(ck); 
		break;
	case TYPE_VGAN: 
		AvailableVegan.enqueue(ck); 
		break;
	case TYPE_VIP: 
		AvailableVIP.enqueue(ck); 
		break;
	case TYPE_FROZEN: 
		AvailableFrozen.enqueue(ck); 
		break;
	case TYPE_CATERING: 
		AvailableCatering.enqueue(ck); 
		break;
	default: 
		break;
	}
}


void Restaurant::CheckAutoPromotion(int TS) //ramadan
{
	Queue<Order*> tempQueue;
	Order* ord;
	
	while (WaitingNormal.dequeue(ord)) 
	{
		if (TS - ord->GetArrTime() >= AutoP) 
		{
			ord->setType(TYPE_VIP);
			ord->SetAutoPromoted(true);
			WaitingVIP.enqueue(ord);
			autoPromotedCount++;
			totalNormalOrders--;
			totalVIPOrders++;
		}
		else 
		{
			tempQueue.enqueue(ord);
		}
	}
	
	while (tempQueue.dequeue(ord)) 
	{
		WaitingNormal.enqueue(ord);
	}
}



void Restaurant::ProcessBreaksAndInjuries(int TS)  //ramadan
{
	int cnt;
	Cook** arr = BreakingCooks.toArray(cnt);
	
	for (int i = cnt - 1; i >= 0; i--) 
	{
		Cook* ck = arr[i];
		ck->AddBreakTime(1);
		if (ck->GetBreakEndTime() <= TS) 
		{
			ck->EndBreak();
			ReturnCookToAvailable(ck);
			Cook* temp;
			BreakingCooks.DeleteAt(i, temp);
		}
	}
	delete[] arr;
	
	arr = InjuredCooks.toArray(cnt);
	for (int i = cnt - 1; i >= 0; i--) 
	{
		Cook* ck = arr[i];
		ck->AddInjuryTime(1);
		if (ck->GetInjuryEndTime() <= TS) 
		{
			ck->EndInjury();
			ReturnCookToAvailable(ck);
			Cook* temp;
			InjuredCooks.DeleteAt(i, temp);
		}
	}
	delete[] arr;
}

void Restaurant::UpdateCookStats(int TS) //ramadan
{
	int cnt;
	Cook** arr;
	
	arr = AvailableNormal.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		arr[i]->AddIdleTime(1);
	delete[] arr;
	
	arr = AvailableVegan.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		arr[i]->AddIdleTime(1);
	delete[] arr;
	
	arr = AvailableVIP.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		arr[i]->AddIdleTime(1);
	delete[] arr;
	
	arr = AvailableFrozen.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		arr[i]->AddIdleTime(1);
	delete[] arr;
	
	arr = AvailableCatering.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		arr[i]->AddIdleTime(1);
	delete[] arr;
}


void Restaurant::PrepareDrawingList() // Ahmed
{
	pGUI->ResetDrawingList();
	
	int cnt;
	Cook** cooks = AllCooks.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		pGUI->AddToDrawingList(cooks[i]);
	delete[] cooks;

	Order** arr;

	arr = WaitingNormal.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		pGUI->AddToDrawingList(arr[i]);
	delete[] arr;

	arr = WaitingVegan.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		pGUI->AddToDrawingList(arr[i]);
	delete[] arr;

	arr = WaitingVIP.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		pGUI->AddToDrawingList(arr[i]);
	delete[] arr;

	arr = WaitingFrozen.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		pGUI->AddToDrawingList(arr[i]);
	delete[] arr;

	arr = WaitingCatering.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		pGUI->AddToDrawingList(arr[i]);
	delete[] arr;

	InService** isvarr = InServiceList.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		pGUI->AddToDrawingList(isvarr[i]->order);
	delete[] isvarr;

	arr = FinishedOrders.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
		pGUI->AddToDrawingList(arr[i]);
	delete[] arr;
}

void Restaurant::SortResults()  // Ahmed
{
	int cnt;
	OrderResult** arr = Results.toArray(cnt);
	
	for (int i = 0; i < cnt - 1; i++) 
	{
		for (int j = 0; j < cnt - i - 1; j++) 
		{
			bool doSwap = false;
			if (arr[j]->FT > arr[j+1]->FT) 
				doSwap = true;
			else if (arr[j]->FT == arr[j+1]->FT && arr[j]->ST > arr[j+1]->ST) 
				doSwap = true;
			
			if (doSwap) 
			{
				OrderResult* temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
	
	Results.DeleteAll();
	for (int i = 0; i < cnt; i++) 
	{
		Results.InsertEnd(arr[i]);
	}
	delete[] arr;
}

void Restaurant::Phase2Simulation(PROG_MODE mode) //Ahmed
{
	CurrentTimeStep = 1;
	PrepareDrawingList();

	bool isInteractive = (mode == MODE_INTR);
	bool isStep = (mode == MODE_STEP);
	bool isSilent = (mode == MODE_SLNT);

	while (true) 
	{
		ExecuteEvents(CurrentTimeStep);
		CheckAutoPromotion(CurrentTimeStep);
		ProcessBreaksAndInjuries(CurrentTimeStep);
		FinishCompletedOrders(CurrentTimeStep);
		TryAssignWaitingOrders(CurrentTimeStep);
		UpdateCookStats(CurrentTimeStep);

		if (!isSilent) 
		{
			PrepareDrawingList();
			pGUI->UpdateInterface();
			
			int wn = WaitingNormal.getCount();
			int wg = WaitingVegan.getCount();
			int wv = WaitingVIP.getCount();
			
			int an = AvailableNormal.getCount();
			int ag = AvailableVegan.getCount();
			int av = AvailableVIP.getCount();
			
			string msg = "TS:" + to_string(CurrentTimeStep) + 
				" Wait[N:" + to_string(wn) + " G:" + to_string(wg) + " V:" + to_string(wv) + "]" +
				" Avail[N:" + to_string(an) + " G:" + to_string(ag) + " V:" + to_string(av) + "]" +
				" Done:" + to_string(Results.getCount());
			pGUI->PrintMessage(msg);
			
			if (isInteractive) 
			{
				pGUI->waitForClick();
			}
			else if (isStep) 
			{
				Sleep(1000);
			}
		}

		if (EventsQueue.isEmpty() && InServiceList.isEmpty() && 
			WaitingNormal.isEmpty() && WaitingVegan.isEmpty() && WaitingVIP.isEmpty() &&
			WaitingFrozen.isEmpty() && WaitingCatering.isEmpty() &&
			BreakingCooks.isEmpty() && InjuredCooks.isEmpty())
			break;

		CurrentTimeStep++;
	}

	WriteOutputFile();
	pGUI->PrintMessage("Simulation Complete! Output written to " + inputFileName + "_output.txt");
	pGUI->waitForClick();
}

void Restaurant::Phase1SimpleSimulation(PROG_MODE mode) //Ahmed
{
	CurrentTimeStep = 1;
	PrepareDrawingList();

	bool isInteractive = (mode == MODE_INTR);
	bool isStep = (mode == MODE_STEP);

	while (true) 
	{
		ExecuteEvents(CurrentTimeStep);

		Order* ord;
		while (WaitingNormal.peekFront(ord) && CurrentTimeStep - ord->GetArrTime() >= AutoP) 
		{
			WaitingNormal.dequeue(ord);
			ord->setType(TYPE_VIP);
			WaitingVIP.enqueue(ord);
		}

		Order* o = nullptr;
		if (!WaitingVIP.isEmpty()) 
		{
			Order* top = nullptr;
			WaitingVIP.peekFront(top);
			if (top && top->GetArrTime() < CurrentTimeStep) 
			{
				WaitingVIP.dequeue(o);
				o->setStatus(SRV);
				o->SetServTime(CurrentTimeStep);
				Phase1InService.InsertEnd(o);
			}
		}
		if (!WaitingVegan.isEmpty()) 
		{
			Order* topVegan = nullptr;
			if (WaitingVegan.peekFront(topVegan) && topVegan->GetArrTime() < CurrentTimeStep) 
			{
				WaitingVegan.dequeue(o);
				o->setStatus(SRV);
				o->SetServTime(CurrentTimeStep);
				Phase1InService.InsertEnd(o);
			}
		}
		if (!WaitingNormal.isEmpty()) 
		{
			Order* topNormal = nullptr;
			if (WaitingNormal.peekFront(topNormal) && topNormal->GetArrTime() < CurrentTimeStep) 
			{
				WaitingNormal.dequeue(o);
				o->setStatus(SRV);
				o->SetServTime(CurrentTimeStep);
				Phase1InService.InsertEnd(o);
			}
		}

		if (CurrentTimeStep % 5 == 0 && !Phase1InService.isEmpty()) 
		{
			Order* finished;
			Phase1InService.removeHead(finished);
			finished->setStatus(DONE);
			finished->SetFinishTime(CurrentTimeStep);
			FinishedOrders.enqueue(finished);
		}

		PrepareDrawingList();
		pGUI->UpdateInterface();
		
		if (isInteractive) 
		{
			pGUI->waitForClick();
		}
		else if (isStep) 
		{
			Sleep(1000);
		}

		if (EventsQueue.isEmpty() && Phase1InService.isEmpty() && 
			WaitingNormal.isEmpty() && WaitingVegan.isEmpty() && WaitingVIP.isEmpty())
			break;

		CurrentTimeStep++;
	}

	pGUI->PrintMessage("Phase-1 Simple Simulation Finished");
}
//Ahmed
void Restaurant::Phase1Simulation(PROG_MODE mode) 
{
	Phase1SimpleSimulation(mode);
}


void Restaurant::WriteOutputFile() // Ahmed
{
	string outName = inputFileName + "_output.txt";
	ofstream outFile(outName);
	
	if (!outFile.is_open()) 
		return;
	
	SortResults();
	
	int cnt;
	OrderResult** resArr = Results.toArray(cnt);
	
	outFile << "FT\tID\tAT\tWT\tST\n";
	for (int i = 0; i < cnt; i++) 
	{
		outFile << resArr[i]->FT << "\t" << resArr[i]->ID << "\t" 
			<< resArr[i]->AT << "\t" << resArr[i]->WT << "\t" << resArr[i]->ST << "\n";
	}
	
	int totalOrders = totalNormalOrders + totalVeganOrders + totalVIPOrders + 
		totalFrozenOrders + totalCateringOrders;
	outFile << "\nOrders: " << totalOrders << " [Norm:" << totalNormalOrders 
		<< ", Veg:" << totalVeganOrders << ", VIP:" << totalVIPOrders 
		<< ", Frozen:" << totalFrozenOrders << ", Catering:" << totalCateringOrders << "]\n";
	
	int numN = 0, numG = 0, numV = 0, numF = 0, numC = 0;
	Cook** cooks = AllCooks.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
	{
		switch (cooks[i]->GetType())
		{
		case TYPE_NRM: numN++; break;
		case TYPE_VGAN: numG++; break;
		case TYPE_VIP: numV++; break;
		case TYPE_FROZEN: numF++; break;
		case TYPE_CATERING: numC++; break;
		default: break;
		}
	}
	outFile << "Cooks: " << AllCooks.getCount() << " [Norm:" << numN 
		<< ", Veg:" << numG << ", VIP:" << numV 
		<< ", Frozen:" << numF << ", Catering:" << numC << "]\n";
	
	double totalWT = 0, totalST = 0;
	OrderResult** resArr2 = Results.toArray(cnt);
	for (int i = 0; i < cnt; i++) 
	{
		totalWT += resArr2[i]->WT;
		totalST += resArr2[i]->ST;
	}
	delete[] resArr2;
	
	int resCnt = Results.getCount();
	if (resCnt > 0) 
	{
		outFile << fixed << setprecision(2);
		outFile << "Avg Wait = " << (totalWT / resCnt) << ", Avg Serv = " << (totalST / resCnt) << "\n";
	}
	
	double autoPercent = 0;
	if (totalNormalOrders + autoPromotedCount > 0) 
	{
		autoPercent = static_cast<double>(autoPromotedCount) / (totalNormalOrders + autoPromotedCount) * 100.0;
	}
	outFile << "Auto-promoted: " << autoPromotedCount << " (" << fixed << setprecision(1) << autoPercent << "%)\n";
	outFile << "Late Orders: " << lateOrdersCount << "\n";
	
	outFile << "\n--- Per-Cook Statistics ---\n";
	for (int i = 0; i < cnt; i++) 
	{
		Cook* c = cooks[i];
		string typeStr;
		switch (c->GetType())
		{
		case TYPE_NRM: typeStr = "N"; break;
		case TYPE_VGAN: typeStr = "G"; break;
		case TYPE_VIP: typeStr = "V"; break;
		case TYPE_FROZEN: typeStr = "F"; break;
		case TYPE_CATERING: typeStr = "C"; break;
		default: typeStr = "?"; break;
		}
		outFile << "Cook " << typeStr << c->GetID() << " (Speed:" << c->GetBaseSpeed() << "): ";
		outFile << "Orders [Norm:" << c->GetHandledNormal() 
			<< ", Veg:" << c->GetHandledVegan() 
			<< ", VIP:" << c->GetHandledVIP() << "], ";
		outFile << "Busy: " << c->GetBusyTime() 
			<< ", Idle: " << c->GetIdleTime() 
			<< ", Break/Injury: " << (c->GetBreakTime() + c->GetInjuryTime()) << ", ";
		outFile << "Utilization: " << fixed << setprecision(1) << c->GetUtilization() << "%\n";
	}
	
	delete[] cooks;
	delete[] resArr;
	outFile.close();
}