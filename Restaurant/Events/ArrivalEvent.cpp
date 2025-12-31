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

    switch (OrdType)
    {
    case TYPE_NRM:
        pRest->AddWaitingNormal(pOrd);
        break;
    case TYPE_VGAN:
        pRest->AddWaitingVegan(pOrd);
        break;
    case TYPE_VIP:
        pRest->AddWaitingVIP(pOrd);
        break;
    case TYPE_FROZEN:
        pRest->AddWaitingFrozen(pOrd);
        break;
    case TYPE_CATERING:
        pRest->AddWaitingCatering(pOrd);
        break;
    default:
        pRest->AddWaitingNormal(pOrd);
        break;
    }
}


