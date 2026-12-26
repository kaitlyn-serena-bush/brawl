#pragma once

#include <so/so_null.h>
#include <types.h>

// HYPOTHESIS: parameter lists of unreferenced slots.
class soDebugModule : public soNullable {
public:
    virtual ~soDebugModule() { }
    virtual void proc() = 0;
    virtual void update() = 0;
    virtual void render() = 0;
    virtual bool isDamageLock() = 0;
    virtual bool isDisplayModel() = 0;
    virtual void sleep() = 0;
    virtual bool isSleep() = 0;
    virtual void addDebugRay() = 0;
    virtual void addDebugDamage() = 0;
    virtual int getColorBlendStatus() = 0;
    virtual const char* getStatusName() = 0;
    virtual const char* getMotionName() = 0;
    virtual const char* getKineticTypeName() = 0;
    virtual const char* getSituationName() = 0;
    virtual const char* getGroundCorrectName() = 0;
    virtual void debugPrintInsideEventInfo() = 0;
    virtual bool isPrintChangeStatus() = 0;
    virtual bool isPrintChangeMotion() = 0;
    virtual bool isDamageOrbit() = 0;
    virtual bool isDebugTarget();
    virtual bool isSubFlag();
};

inline bool soDebugModule::isDebugTarget() { return false; }
inline bool soDebugModule::isSubFlag() { return false; }

class soDebugModuleNull : public soDebugModule {
public:
    soDebugModuleNull() { }
    virtual ~soDebugModuleNull() { }
    virtual void proc() { }
    virtual void update() { }
    virtual void render() { }
    virtual bool isDamageLock() { return false; }
    virtual bool isDisplayModel() { return true; }
    virtual void sleep() { }
    virtual bool isSleep() { return true; }
    virtual void addDebugRay() { }
    virtual void addDebugDamage() { }
    virtual int getColorBlendStatus() { return 0; }
    virtual const char* getStatusName() { return NULL; }
    virtual const char* getMotionName() { return NULL; }
    virtual const char* getKineticTypeName() { return NULL; }
    virtual const char* getSituationName() { return NULL; }
    virtual const char* getGroundCorrectName() { return NULL; }
    virtual void debugPrintInsideEventInfo() { }
    virtual bool isPrintChangeStatus() { return false; }
    virtual bool isPrintChangeMotion() { return false; }
    virtual bool isDamageOrbit() { return false; }
};
