#pragma once

#include <so/event/so_event_manage_module_impl.h>

class soEventManageModuleNull : public soEventManageModule {
public:
    soEventManageModuleNull() : soEventManageModule(true) { }
    virtual soEventUnit* getEventUnit(short) { return &g_soEventUnitPureNull; }
    virtual s16 getManageId() { return -1; }
    virtual u32 getObserverSize(u32 index) { return 0; }
    virtual u32 getObserverCapacity(u32 index) { return 0; }
    virtual bool isExist(short) { return false; }
    virtual void eraseObserver(u32, int) { }
    virtual bool isNullUnit(u32) { return true; }
    virtual void eraseUnit(u32) { }
    virtual s16 addUnit(soEventUnit*) { return -1; }
};
