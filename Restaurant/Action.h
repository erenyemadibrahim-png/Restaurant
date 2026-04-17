#pragma once

#include <iostream>
using namespace std;

class Action
{
private:
	int ActionTime;
	int OrderID;

public:
	Action() {}
	virtual void Act(Restaurant* pRest) = 0;

};
class RequestAction : public Action {

};
class CancelAction : public Action {

}; 