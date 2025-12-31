#include <cstdlib>
#include <time.h>
#include <iostream>
#include <iomanip>
using namespace std;
#include <fstream>
#include "Restaurant.h"
#include "..\Events\ArrivalEvent.h"
#include "..\Events\CancellationEvent.h"
#include "..\Events\PromotionEvent.h"
#include <string>

Restaurant::Restaurant() 
{
	pGUI = NULL;
	totalNormalOrders = 0;
	totalVeganOrders = 0;
	totalVIPOrders = 0;
	autoPromotedCount = 0;
	lateOrdersCount = 0;
	srand((unsigned)time(NULL));
}

void Restaurant::RunSimulation()
{
	pGUI = new GUI;
	PROG_MODE mode = pGUI->getGUIMode();
	LoadInputFile();
	Phase2Simulation(mode);
}

void Restaurant::ExecuteEvents(int CurrentTimeStep)
{
	Event *pE;
	while(EventsQueue.peekFront(pE))
	{
		if(pE->getEventTime() > CurrentTimeStep)
			return;

		pE->Execute(this);
		EventsQueue.dequeue(pE);
		delete pE;
	}
}

Restaurant::~Restaurant()
{
	if (pGUI)
		delete pGUI;
	
	int cnt;
	Cook** cooks = AllCooks.toArray(cnt);
	for (int i = 0; i < cnt; i++) delete cooks[i];
	delete[] cooks;
	
	Order** orders = FinishedOrders.toArray(cnt);
	for (int i = 0; i < cnt; i++) delete orders[i];
	delete[] orders;
	
	OrderResult** res = Results.toArray(cnt);
	for (int i = 0; i < cnt; i++) delete res[i];
	delete[] res;
	
	InService** isv = InServiceList.toArray(cnt);
	for (int i = 0; i < cnt; i++) delete isv[i];
	delete[] isv;
}

void Restaurant::FillDrawingList()
{
}

void Restaurant::LoadInputFile() {
	pGUI->PrintMessage("Enter input file name (without .txt): ");
	inputFileName = pGUI->GetString();
	string fname = inputFileName + ".txt";

	ifstream file(fname);
	if (!file.is_open()) {
		pGUI->PrintMessage("File not found!");
		return;
	}

	int N, G, V;
	file >> N >> G >> V;
	int SN, SG, SV;
	file >> SN >> SG >> SV;
	file >> BO >> BN >> BG >> BV;
	file >> AutoP;
	int EV;
	file >> EV;

	int cookID = 1;
	for (int i = 0; i < N; i++) {
		Cook* c = new Cook();
		c->setID(cookID++);
		c->setType(TYPE_NRM);
		c->setBaseSpeed(SN);
		c->setOrdersBeforeBreak(BO);
		c->setBreakDuration(BN);
		AvailableNormal.enqueue(c);
		AllCooks.InsertEnd(c);
	}
	for (int i = 0; i < G; i++) {
		Cook* c = new Cook();
		c->setID(cookID++);
		c->setType(TYPE_VGAN);
		c->setBaseSpeed(SG);
		c->setOrdersBeforeBreak(BO);
		c->setBreakDuration(BG);
		AvailableVegan.enqueue(c);
		AllCooks.InsertEnd(c);
	}
	for (int i = 0; i < V; i++) {
		Cook* c = new Cook();
		c->setID(cookID++);
		c->setType(TYPE_VIP);
		c->setBaseSpeed(SV);
		c->setOrdersBeforeBreak(BO);
		c->setBreakDuration(BV);
		AvailableVIP.enqueue(c);
		AllCooks.InsertEnd(c);
	}

	for (int i = 0; i < EV; i++) {
		char etype;
		file >> etype;
		if (etype == 'R') {
			char typc; int ts, id, size; double mony;
			file >> typc >> ts >> id >> size >> mony;
			ORD_TYPE typ = (typc == 'N') ? TYPE_NRM : (typc == 'G') ? TYPE_VGAN : TYPE_VIP;
			EventsQueue.enqueue(new ArrivalEvent(ts, id, typ, size, mony));
		}
		else if (etype == 'X') {
			int ts, id;
			file >> ts >> id;
			EventsQueue.enqueue(new CancellationEvent(ts, id));
		}
		else if (etype == 'P') {
			int ts, id; double extra;
			file >> ts >> id >> extra;
			EventsQueue.enqueue(new PromotionEvent(ts, id, extra));
		}
	}
	file.close();
}

void Restaurant::AddWaitingNormal(Order* p) { 
	WaitingNormal.enqueue(p); 
	totalNormalOrders++;
}

void Restaurant::AddWaitingVegan(Order* p) { 
	WaitingVegan.enqueue(p); 
	totalVeganOrders++;
}

void Restaurant::AddWaitingVIP(Order* p) { 
	WaitingVIP.enqueue(p); 
	totalVIPOrders++;
}

Cook* Restaurant::GetAvailableCookForVIP() {
	Cook* ck = nullptr;
	if (AvailableVIP.dequeue(ck)) return ck;
	if (AvailableNormal.dequeue(ck)) return ck;
	if (AvailableVegan.dequeue(ck)) return ck;
	return nullptr;
}

Cook* Restaurant::GetAvailableCookForVegan() {
	Cook* ck = nullptr;
	if (AvailableVegan.dequeue(ck)) return ck;
	return nullptr;
}

Cook* Restaurant::GetAvailableCookForNormal() {
	Cook* ck = nullptr;
	if (AvailableNormal.dequeue(ck)) return ck;
	if (AvailableVIP.dequeue(ck)) return ck;
	return nullptr;
}

void Restaurant::ReturnCookToAvailable(Cook* ck) {
	ORD_TYPE ct = ck->GetType();
	if (ct == TYPE_NRM) AvailableNormal.enqueue(ck);
	else if (ct == TYPE_VGAN) AvailableVegan.enqueue(ck);
	else AvailableVIP.enqueue(ck);
}

void Restaurant::AssignCookToOrder(Cook* ck, Order* ord, int TS) {
	ord->setStatus(SRV);
	ord->SetServTime(TS);
	ord->SetWaitTime(TS - ord->GetArrTime());
	
	int neededSteps = (ord->GetRemainingSize() + ck->GetSpeed() - 1) / ck->GetSpeed();
	if (neededSteps < 1) neededSteps = 1;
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

bool Restaurant::TryPreemptForVIP(Order* vipOrder, int TS) {
	int bestIdx = -1;
	int minServed = 999999;
	
	int cnt;
	InService** arr = InServiceList.toArray(cnt);
	
	for (int i = 0; i < cnt; i++) {
		if (arr[i]->order->GetType() == TYPE_NRM) {
			int served = (TS - arr[i]->startTS) * arr[i]->cook->GetSpeed();
			if (served < minServed) {
				minServed = served;
				bestIdx = i;
			}
		}
	}
	
	if (bestIdx == -1) {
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

bool Restaurant::TryAssignWaitingOrders(int TS) {
	bool assignedAny = false;
	Cook* ck = nullptr;
	Order* o = nullptr;

	WaitingVIP.setCurrentTS(TS);
	WaitingVIP.reorderAll();

	while (!WaitingVIP.isEmpty()) {
		WaitingVIP.peekFront(o);
		if (o->GetArrTime() >= TS) break;
		
		ck = GetAvailableCookForVIP();
		if (ck) {
			WaitingVIP.dequeue(o);
			AssignCookToOrder(ck, o, TS);
			assignedAny = true;
		}
		else {
			WaitingVIP.dequeue(o);
			if (TryPreemptForVIP(o, TS)) {
				assignedAny = true;
			}
			else {
				WaitingVIP.enqueue(o);
				break;
			}
		}
	}

	while (!WaitingVegan.isEmpty()) {
		Order* topVegan = nullptr;
		WaitingVegan.peekFront(topVegan);
		if (topVegan->GetArrTime() >= TS) break;
		
		ck = GetAvailableCookForVegan();
		if (!ck) break;
		
		WaitingVegan.dequeue(o);
		AssignCookToOrder(ck, o, TS);
		assignedAny = true;
	}

	while (!WaitingNormal.isEmpty()) {
		Order* topNormal = nullptr;
		WaitingNormal.peekFront(topNormal);
		if (topNormal->GetArrTime() >= TS) break;
		
		ck = GetAvailableCookForNormal();
		if (!ck) break;
		
		WaitingNormal.dequeue(o);
		AssignCookToOrder(ck, o, TS);
		assignedAny = true;
	}

	return assignedAny;
}

void Restaurant::CheckAutoPromotion(int TS) {
	Queue<Order*> tempQueue;
	Order* ord;
	
	while (WaitingNormal.dequeue(ord)) {
		if (TS - ord->GetArrTime() >= AutoP) {
			ord->setType(TYPE_VIP);
			ord->SetAutoPromoted(true);
			WaitingVIP.enqueue(ord);
			autoPromotedCount++;
			totalNormalOrders--;
			totalVIPOrders++;
		}
		else {
			tempQueue.enqueue(ord);
		}
	}
	
	while (tempQueue.dequeue(ord)) {
		WaitingNormal.enqueue(ord);
	}
}

void Restaurant::FinishCompletedOrders(int TS) {
	int cnt;
	InService** arr = InServiceList.toArray(cnt);
	
	for (int i = cnt - 1; i >= 0; i--) {
		if (arr[i]->finishTS <= TS) {
			Order* ord = arr[i]->order;
			Cook* ck = arr[i]->cook;
			
			ord->setStatus(DONE);
			ord->SetFinishTime(TS);
			
			int serviceTime = TS - ord->GetServTime();
			ck->AddBusyTime(serviceTime);
			ck->ApplyFatigue();
			
			if (ord->IsLate()) lateOrdersCount++;
			
			OrderResult* res = new OrderResult();
			res->FT = ord->GetFinishTime();
			res->ID = ord->GetID();
			res->AT = ord->GetArrTime();
			res->WT = ord->GetWaitTime();
			res->ST = serviceTime;
			Results.InsertEnd(res);
			
			FinishedOrders.enqueue(ord);
			
			ck->SetStatus(COOK_AVAIL);
			
			if (ck->NeedsBreak()) {
				int vipWaiting = WaitingVIP.getCount();
				if (vipWaiting > 5) {
					ck->ApplyOvertimePenalty();
					ReturnCookToAvailable(ck);
				}
				else {
					ck->StartBreak(TS);
					BreakingCooks.InsertEnd(ck);
				}
			}
			else {
				if (ck->CheckForInjury()) {
					ck->StartInjury(TS, 5);
					InjuredCooks.InsertEnd(ck);
				}
				else {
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

void Restaurant::ProcessBreaksAndInjuries(int TS) {
	int cnt;
	Cook** arr = BreakingCooks.toArray(cnt);
	
	for (int i = cnt - 1; i >= 0; i--) {
		Cook* ck = arr[i];
		ck->AddBreakTime(1);
		if (ck->GetBreakEndTime() <= TS) {
			ck->EndBreak();
			ReturnCookToAvailable(ck);
			Cook* temp;
			BreakingCooks.DeleteAt(i, temp);
		}
	}
	delete[] arr;
	
	arr = InjuredCooks.toArray(cnt);
	for (int i = cnt - 1; i >= 0; i--) {
		Cook* ck = arr[i];
		ck->AddInjuryTime(1);
		if (ck->GetInjuryEndTime() <= TS) {
			ck->EndInjury();
			ReturnCookToAvailable(ck);
			Cook* temp;
			InjuredCooks.DeleteAt(i, temp);
		}
	}
	delete[] arr;
}

void Restaurant::UpdateCookStats(int TS) {
	int cntN, cntG, cntV;
	Cook** arrN = AvailableNormal.toArray(cntN);
	for (int i = 0; i < cntN; i++) arrN[i]->AddIdleTime(1);
	delete[] arrN;
	
	Cook** arrG = AvailableVegan.toArray(cntG);
	for (int i = 0; i < cntG; i++) arrG[i]->AddIdleTime(1);
	delete[] arrG;
	
	Cook** arrV = AvailableVIP.toArray(cntV);
	for (int i = 0; i < cntV; i++) arrV[i]->AddIdleTime(1);
	delete[] arrV;
}

void Restaurant::PromoteNormalOrder(int orderID, double extraMoney) {
	Queue<Order*> tempQueue;
	Order* ord;
	bool found = false;
	
	while (WaitingNormal.dequeue(ord)) {
		if (!found && ord->GetID() == orderID) {
			ord->setType(TYPE_VIP);
			ord->setTotalMoney(ord->getTotalMoney() + extraMoney);
			WaitingVIP.enqueue(ord);
			found = true;
			totalNormalOrders--;
			totalVIPOrders++;
		}
		else {
			tempQueue.enqueue(ord);
		}
	}
	
	while (tempQueue.dequeue(ord)) {
		WaitingNormal.enqueue(ord);
	}
}

void Restaurant::PrepareDrawingList() {
	pGUI->ResetDrawingList();
	
	int cnt;
	Cook** cooks = AllCooks.toArray(cnt);
	for (int i = 0; i < cnt; i++) pGUI->AddToDrawingList(cooks[i]);
	delete[] cooks;

	Order** arr;

	arr = WaitingNormal.toArray(cnt);
	for (int i = 0; i < cnt; i++) pGUI->AddToDrawingList(arr[i]);
	delete[] arr;

	arr = WaitingVegan.toArray(cnt);
	for (int i = 0; i < cnt; i++) pGUI->AddToDrawingList(arr[i]);
	delete[] arr;

	arr = WaitingVIP.toArray(cnt);
	for (int i = 0; i < cnt; i++) pGUI->AddToDrawingList(arr[i]);
	delete[] arr;

	InService** isvarr = InServiceList.toArray(cnt);
	for (int i = 0; i < cnt; i++) pGUI->AddToDrawingList(isvarr[i]->order);
	delete[] isvarr;

	arr = FinishedOrders.toArray(cnt);
	for (int i = 0; i < cnt; i++) pGUI->AddToDrawingList(arr[i]);
	delete[] arr;
}

void Restaurant::SortResults() {
	int cnt;
	OrderResult** arr = Results.toArray(cnt);
	
	for (int i = 0; i < cnt - 1; i++) {
		for (int j = 0; j < cnt - i - 1; j++) {
			bool swap = false;
			if (arr[j]->FT > arr[j+1]->FT) swap = true;
			else if (arr[j]->FT == arr[j+1]->FT && arr[j]->ST > arr[j+1]->ST) swap = true;
			
			if (swap) {
				OrderResult* temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
	
	Results.DeleteAll();
	for (int i = 0; i < cnt; i++) {
		Results.InsertEnd(arr[i]);
	}
	delete[] arr;
}

void Restaurant::Phase2Simulation(PROG_MODE mode) {
	CurrentTimeStep = 1;
	PrepareDrawingList();

	bool isInteractive = (mode == MODE_INTR);
	bool isStep = (mode == MODE_STEP);
	bool isSilent = (mode == MODE_SLNT);

	while (true) {
		ExecuteEvents(CurrentTimeStep);
		CheckAutoPromotion(CurrentTimeStep);
		ProcessBreaksAndInjuries(CurrentTimeStep);
		FinishCompletedOrders(CurrentTimeStep);
		TryAssignWaitingOrders(CurrentTimeStep);
		UpdateCookStats(CurrentTimeStep);

		if (!isSilent) {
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
			
			if (isInteractive) {
				pGUI->waitForClick();
			}
			else if (isStep) {
				Sleep(1000);
			}
		}

		if (EventsQueue.isEmpty() && InServiceList.isEmpty() && 
			WaitingNormal.isEmpty() && WaitingVegan.isEmpty() && WaitingVIP.isEmpty() &&
			BreakingCooks.isEmpty() && InjuredCooks.isEmpty())
			break;

		CurrentTimeStep++;
	}

	WriteOutputFile();
	pGUI->PrintMessage("Simulation Complete! Output written to " + inputFileName + "_output.txt");
	pGUI->waitForClick();
}

void Restaurant::Phase1SimpleSimulation(PROG_MODE mode) {
	CurrentTimeStep = 1;
	PrepareDrawingList();

	bool isInteractive = (mode == MODE_INTR);
	bool isStep = (mode == MODE_STEP);

	while (true) {
		ExecuteEvents(CurrentTimeStep);

		Order* ord;
		while (WaitingNormal.peekFront(ord) && CurrentTimeStep - ord->GetArrTime() >= AutoP) {
			WaitingNormal.dequeue(ord);
			ord->setType(TYPE_VIP);
			WaitingVIP.enqueue(ord);
		}

		Order* o = nullptr;
		if (!WaitingVIP.isEmpty()) {
			Order* top = nullptr;
			WaitingVIP.peekFront(top);
			if (top && top->GetArrTime() < CurrentTimeStep) {
				WaitingVIP.dequeue(o);
				o->setStatus(SRV);
				o->SetServTime(CurrentTimeStep);
				Phase1InService.InsertEnd(o);
			}
		}
		if (!WaitingVegan.isEmpty()) {
			Order* topVegan = nullptr;
			if (WaitingVegan.peekFront(topVegan) && topVegan->GetArrTime() < CurrentTimeStep) {
				WaitingVegan.dequeue(o);
				o->setStatus(SRV);
				o->SetServTime(CurrentTimeStep);
				Phase1InService.InsertEnd(o);
			}
		}
		if (!WaitingNormal.isEmpty()) {
			Order* topNormal = nullptr;
			if (WaitingNormal.peekFront(topNormal) && topNormal->GetArrTime() < CurrentTimeStep) {
				WaitingNormal.dequeue(o);
				o->setStatus(SRV);
				o->SetServTime(CurrentTimeStep);
				Phase1InService.InsertEnd(o);
			}
		}

		if (CurrentTimeStep % 5 == 0 && !Phase1InService.isEmpty()) {
			Order* finished;
			Phase1InService.removeHead(finished);
			finished->setStatus(DONE);
			finished->SetFinishTime(CurrentTimeStep);
			FinishedOrders.enqueue(finished);
		}

		PrepareDrawingList();
		pGUI->UpdateInterface();
		
		if (isInteractive) {
			pGUI->waitForClick();
		}
		else if (isStep) {
			Sleep(1000);
		}

		if (EventsQueue.isEmpty() && Phase1InService.isEmpty() && 
			WaitingNormal.isEmpty() && WaitingVegan.isEmpty() && WaitingVIP.isEmpty())
			break;

		CurrentTimeStep++;
	}

	pGUI->PrintMessage("Phase-1 Simple Simulation Finished");
}

void Restaurant::Phase1Simulation(PROG_MODE mode) {
	Phase1SimpleSimulation(mode);
}

void Restaurant::CancelNormalOrder(int orderID)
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

void Restaurant::WriteOutputFile() {
	string outName = inputFileName + "_output.txt";
	ofstream outFile(outName);
	
	if (!outFile.is_open()) return;
	
	SortResults();
	
	int cnt;
	OrderResult** resArr = Results.toArray(cnt);
	
	outFile << "FT\tID\tAT\tWT\tST\n";
	for (int i = 0; i < cnt; i++) {
		outFile << resArr[i]->FT << "\t" << resArr[i]->ID << "\t" 
			<< resArr[i]->AT << "\t" << resArr[i]->WT << "\t" << resArr[i]->ST << "\n";
	}
	
	int totalOrders = totalNormalOrders + totalVeganOrders + totalVIPOrders;
	outFile << "\nOrders: " << totalOrders << " [Norm:" << totalNormalOrders 
		<< ", Veg:" << totalVeganOrders << ", VIP:" << totalVIPOrders << "]\n";
	
	int numN = 0, numG = 0, numV = 0;
	Cook** cooks = AllCooks.toArray(cnt);
	for (int i = 0; i < cnt; i++) {
		if (cooks[i]->GetType() == TYPE_NRM) numN++;
		else if (cooks[i]->GetType() == TYPE_VGAN) numG++;
		else numV++;
	}
	outFile << "Cooks: " << AllCooks.getCount() << " [Norm:" << numN 
		<< ", Veg:" << numG << ", VIP:" << numV << "]\n";
	
	double totalWT = 0, totalST = 0;
	OrderResult** resArr2 = Results.toArray(cnt);
	for (int i = 0; i < cnt; i++) {
		totalWT += resArr2[i]->WT;
		totalST += resArr2[i]->ST;
	}
	delete[] resArr2;
	
	int resCnt = Results.getCount();
	if (resCnt > 0) {
		outFile << fixed << setprecision(2);
		outFile << "Avg Wait = " << (totalWT / resCnt) << ", Avg Serv = " << (totalST / resCnt) << "\n";
	}
	
	double autoPercent = 0;
	if (totalNormalOrders + autoPromotedCount > 0) {
		autoPercent = (double)autoPromotedCount / (totalNormalOrders + autoPromotedCount) * 100.0;
	}
	outFile << "Auto-promoted: " << autoPromotedCount << " (" << fixed << setprecision(1) << autoPercent << "%)\n";
	outFile << "Late Orders: " << lateOrdersCount << "\n";
	
	outFile << "\n--- Per-Cook Statistics ---\n";
	for (int i = 0; i < cnt; i++) {
		Cook* c = cooks[i];
		string typeStr = (c->GetType() == TYPE_NRM) ? "N" : (c->GetType() == TYPE_VGAN) ? "G" : "V";
		outFile << "Cook " << typeStr << c->GetID() << ": ";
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











