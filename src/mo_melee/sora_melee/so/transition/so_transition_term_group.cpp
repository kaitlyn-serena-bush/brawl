#define SO_ARRAY_VECTOR_NATIVE
#define SO_TRANSITION_TERM_GROUP_UNIT
#define SO_TRANSITION_TERM_GROUP_ASSIGN
#define FT_MODULE_BUILDER
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_MEMBERS_IN_CLASS
template <class T> class soInstanceManagerFullPropertyEccentric;
#include <so/transition/so_transition_module_impl.h>

typedef soInstanceUnitFullProperty<soTransitionTerm> TermUnit;

soTransitionTermGroup::soTransitionTermGroup() : m_transitionTermInstanceManager(NULL) {
    m_unitID = -1;
}

soTransitionTermGroup::soTransitionTermGroup(soArray<TermUnit>* terms) : m_transitionTermInstanceManager(terms) {
    m_unitID = -1;
}

inline void soTransitionTermGroup::clearTransitionTermAllSub() {
    soArrayVector<TermUnit*, 25> terms;
    for (s32 i = 0; i < m_transitionTermInstanceManager.m_array->size(); i++) {
        TermUnit* unit = &m_transitionTermInstanceManager.m_array->at(i);
        static_cast<soArray<TermUnit*>&>(terms).push(unit);
    }
    for (s32 i = 0; i < terms.size(); i++) {
        if (static_cast<soArray<TermUnit*>&>(terms).at(i) != NULL)
            static_cast<soArray<TermUnit*>&>(terms).at(i)->m_element.clearGeneralTerm();
    }
    m_transitionTermInstanceManager.m_array->clear();
    m_unitID = -1;
}

soTransitionTermGroup::~soTransitionTermGroup() {
    clearTransitionTermAllSub();
}

// Only the term array pointer is copied.
soTransitionTermGroup& soTransitionTermGroup::operator=(const soTransitionTermGroup& other) {
    if (this != &other)
        m_transitionTermInstanceManager.m_array = other.m_transitionTermInstanceManager.m_array;
    return *this;
}

u32 soTransitionTermGroup::checkEstablish(soModuleAccesser* moduleAccesser, u32* targetKindOut, int* termIDOut, u32* returnWord, u16* attrMask, soGeneralTermCache* generalTermCache) {
    *targetKindOut = 0;
    *termIDOut = -1;
    soArray<TermUnit>* arr = m_transitionTermInstanceManager.m_array;
    s32 count = arr->size();
    for (s32 i = 0; i < count; i++) {
        TermUnit& unit = arr->at(i);
        bool skip = false;
        if (*(s16*)attrMask != 0) {
            soAttributeFlag flag = unit.getAttribute();
            if ((flag.m_mask & *(s16*)attrMask) == 0)
                skip = true;
        }
        if (skip)
            continue;
        u32 word = 0;
        if (unit.m_element.m_enable.isEnable()) {
            if (unit.m_element.checkEstablish(moduleAccesser, &word, generalTermCache) == 1) {
                *targetKindOut = unit.m_element.m_targetKind;
                *termIDOut = unit.m_id;
                *returnWord = word;
                return 1;
            }
        }
    }
    return 0;
}

void soTransitionTermGroup::enableTerm(int unitId) {
    s32 idx = m_transitionTermInstanceManager.searchIndex(unitId);
    if (idx >= 0)
        m_transitionTermInstanceManager.m_array->at(idx).m_element.m_enable.enable();
}

void soTransitionTermGroup::unableTerm(int unitId) {
    s32 idx = m_transitionTermInstanceManager.searchIndex(unitId);
    if (idx >= 0)
        m_transitionTermInstanceManager.m_array->at(idx).m_element.m_enable.disable();
}

void soTransitionTermGroup::enableTermAll() {
    s32 num = m_transitionTermInstanceManager.m_array->size();
    s32 i = 0;
    if (num > 0) {
        for (; i < num; i++)
            m_transitionTermInstanceManager.m_array->at(i).m_element.m_enable.enable();
    }
}

void soTransitionTermGroup::unableTermAll() {
    s32 num = m_transitionTermInstanceManager.m_array->size();
    s32 i = 0;
    if (num > 0) {
        for (; i < num; i++)
            m_transitionTermInstanceManager.m_array->at(i).m_element.m_enable.disable();
    }
}

int soTransitionTermGroup::addTerm(int unitId, u32 priority, soTransitionTerm* termIn, u16* attr) {
    if (unitId > -1 && m_transitionTermInstanceManager.searchIndex(unitId) >= 0) {
        s32 idx = m_transitionTermInstanceManager.searchIndex(unitId);
        soTransitionTerm* term = &m_transitionTermInstanceManager.m_array->at(idx).m_element;
        term->clearGeneralTerm();
        *term = *termIn;
        term->m_enable.enable();
        m_unitID = unitId;
    } else {
        soAttributeFlag flag(*(s16*)attr);
        m_unitID = m_transitionTermInstanceManager.add(*termIn, unitId, flag, priority);
    }
    return m_unitID;
}

inline void soTransitionTermGroup::addGeneralTermSub(int unitID, soGeneralTerm* term) {
    if (m_transitionTermInstanceManager.m_array->size() > 0) {
        if (unitID <= -1) {
            m_transitionTermInstanceManager.m_array->at(m_transitionTermInstanceManager.m_array->size() - 1).m_element.addGeneralTerm(term);
        } else {
            s32 idx = m_transitionTermInstanceManager.searchIndex(unitID);
            if (idx >= 0)
                m_transitionTermInstanceManager.m_array->at(idx).m_element.addGeneralTerm(term);
        }
    }
}

void soTransitionTermGroup::addGeneralTerm(int unitID, soGeneralTerm term) {
    addGeneralTermSub(unitID, &term);
}

void soTransitionTermGroup::addGeneralTermLastTerm(soGeneralTerm term) {
    addGeneralTermSub(m_unitID, &term);
}

void soTransitionTermGroup::clearTransitionTermAll() {
    clearTransitionTermAllSub();
}

bool soTransitionTermGroup::isFull() {
    return m_transitionTermInstanceManager.m_array->isFull();
}
