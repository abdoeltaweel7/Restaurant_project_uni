#pragma once
#ifndef __CANCELLATION_EVENT_H_
#define __CANCELLATION_EVENT_H_

// Use forward declarations to avoid include errors and reduce dependencies

#include "Event.h"

class CancellationEvent : public Event
{
public:
	// Constructor receives time and order ID
	CancellationEvent(int eTime, int oID);

	// Execute calls the restaurant function to cancel the order
	virtual void Execute(Restaurant* pRest);
};

#endif