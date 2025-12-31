#pragma once
#ifndef __PROMOTION_EVENT_H_
#define __PROMOTION_EVENT_H_

#include "Event.h"

class PromotionEvent : public Event
{
	double ExtraMoney;
public:
	PromotionEvent(int eTime, int oID, double extra);
	virtual void Execute(Restaurant* pRest) override;
};

#endif