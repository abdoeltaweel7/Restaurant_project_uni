#ifndef __ARRIVAL_EVENT_H_
#define __ARRIVAL_EVENT_H_

#include "Event.h"


class ArrivalEvent : public Event
{
    //info about the order ralted to arrival event
    int OrdSize;        // áÇÒã Êßæä ãæÌæÏÉ
    double OrdMoney;    // áÇÒã Êßæä ãæÌæÏÉ
    ORD_TYPE OrdType;

public:
    // ÇáÜconstructor ÇáÌÏíÏ ãÚ default values ÚÔÇä ÇáÜdemo íÔÊÛá æÇáÜPhase 1 ßãÇä
    ArrivalEvent(int eTime, int oID, ORD_TYPE oType, int oSize = 5, double oMoney = 50.0);

    virtual void Execute(Restaurant* pRest) override;
};

#endif