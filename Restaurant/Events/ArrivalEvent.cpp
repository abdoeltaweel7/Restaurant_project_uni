#include "ArrivalEvent.h"
#include "..\Rest\Restaurant.h"




ArrivalEvent::ArrivalEvent(int eTime, int oID, ORD_TYPE oType, int oSize, double oMoney)
    : Event(eTime, oID), OrdType(oType), OrdSize(oSize), OrdMoney(oMoney)
{
}


void ArrivalEvent::Execute(Restaurant* pRest)
{
    Order* pOrd = new Order(OrderID, OrdType);

    pOrd->SetSize(OrdSize);
    pOrd->setTotalMoney(OrdMoney);
    pOrd->SetArrTime(EventTime);        // Ãæ getEventTime()
    pOrd->setStatus(WAIT);

    // Phase 1: äÖíÝ ÇáØáÈ ááÞÇÆãÉ ÇáÕÍíÍÉ
    if (OrdType == TYPE_NRM)
        pRest->AddWaitingNormal(pOrd);
    else if (OrdType == TYPE_VGAN)
        pRest->AddWaitingVegan(pOrd);
    else // VIP
        pRest->AddWaitingVIP(pOrd);
}


