#include "PromotionEvent.h"
#include "..\Rest\Restaurant.h"

PromotionEvent::PromotionEvent(int eTime, int oID, double extra) 
	: Event(eTime, oID), ExtraMoney(extra) {}

void PromotionEvent::Execute(Restaurant* pRest) {
	pRest->PromoteNormalOrder(OrderID, ExtraMoney);
}
