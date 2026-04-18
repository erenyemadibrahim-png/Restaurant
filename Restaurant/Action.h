// Action.h
#pragma once
#include "Defs.h"
#include "Orders.h"

class Restaurant; // forward declare only, NO #include "Restaurant.h"

class Action {
protected:
    int ActionTime;
    int OrderID;
public:
    Action(int time, int id) : ActionTime(time), OrderID(id) {}
    virtual void Act(Restaurant* pRest) = 0;
    virtual void printAction() const = 0;
    int getActionTime() const { return ActionTime; }
    int getOrderID() const { return OrderID; }
    virtual ~Action() {}
};

class RequestAction : public Action {
    OrderType type;
    int size, price;
    int seats, duration;
    bool canShare;
    int distance;
public:
    RequestAction(int time, int id, OrderType type, int size, int price,
                  int seats=0, int duration=0, bool canShare=false, int distance=0)
        : Action(time, id), type(type), size(size), price(price),
          seats(seats), duration(duration), canShare(canShare), distance(distance) {}
        void printAction() const override;
        void Act(Restaurant* pRest) override;
};

class CancelAction : public Action {
public:
    CancelAction(int time, int id) : Action(time, id) {}
    void Act(Restaurant* pRest) override;
    void printAction() const override;
};