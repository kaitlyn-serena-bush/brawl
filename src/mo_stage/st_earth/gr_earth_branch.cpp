// The branch walks the lines of a joint by their index.
#define GR_COLL_LINE_MATERIAL_BYTE
#define GR_COLL_LINE_NO_PAD
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/math/math_triangular.h>
#include <st/stage.h>
#include <types.h>

#include <st_earth/gr_earth.h>

grEarthBranch::grEarthBranch(const char* taskName) : grEarth(taskName) {
    m_node[0] = 0;
    m_pos[0].m_x = 0.0f;
    m_pos[0].m_y = 0.0f;
    m_pos[0].m_z = 0.0f;
    m_phase[0] = 0.0f;
    m_node[1] = 0;
    m_pos[1].m_x = 0.0f;
    m_pos[1].m_y = 0.0f;
    m_pos[1].m_z = 0.0f;
    m_phase[1] = 0.0f;
    m_node[2] = 0;
    m_pos[2].m_x = 0.0f;
    m_pos[2].m_y = 0.0f;
    m_pos[2].m_z = 0.0f;
    m_phase[2] = 0.0f;
    m_node[3] = 0;
    m_pos[3].m_x = 0.0f;
    m_pos[3].m_y = 0.0f;
    m_pos[3].m_z = 0.0f;
    m_phase[3] = 0.0f;
    m_node[4] = 0;
    m_pos[4].m_x = 0.0f;
    m_pos[4].m_y = 0.0f;
    m_pos[4].m_z = 0.0f;
    m_phase[4] = 0.0f;
    m_posLeft.m_x = 0.0f;
    m_posLeft.m_y = 0.0f;
    m_posLeft.m_z = 0.0f;
    m_posRight.m_x = 0.0f;
    m_posRight.m_y = 0.0f;
    m_posRight.m_z = 0.0f;
    m_swing = 0.0f;
    m_swingSpeed = 0.1f;
    m_landTimer = 0.0f;
    m_joint = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 5;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 0x10;
    callback->m_nodeCallbackDatas[1].m_flags |= 0x10;
    callback->m_nodeCallbackDatas[2].m_flags |= 0x10;
    callback->m_nodeCallbackDatas[3].m_flags |= 0x10;
    callback->m_nodeCallbackDatas[4].m_flags |= 0x10;
}

grEarthBranch* grEarthBranch::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grEarthBranch* ground = new (Heaps::StageInstance) grEarthBranch(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grEarthBranch::~grEarthBranch() {
}

bool grEarthBranch::setNode() {
    grGimmick::setNode();
    getNodeIndex(&m_node[0], 0, "tsutaJoint10");
    getNodeIndex(&m_node[1], 0, "tsutaJoint08");
    getNodeIndex(&m_node[2], 0, "tsutaJoint02");
    getNodeIndex(&m_node[3], 0, "tsutaJoint04");
    getNodeIndex(&m_node[4], 0, "tsutaJoint06");
    return false;
}

void grEarthBranch::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateActive(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The branch swings after a fighter landed on it: the node that is the nearest to the fighter is the center of the wave and
// the others follow it. The swing goes down at first and up when the center has gone through the middle.
void grEarthBranch::updateActive(float deltaFrame) {
    m_landTimer = m_landTimer - deltaFrame;
    if (m_landTimer < 0.0f) {
        m_landTimer = 0.0f;
    }
    int center = 2;
    float best = 0.0f;
    for (u8 i = 0; i < 5; i++) {
        if (__fabsf(getPosY(i)) > best) {
            center = i;
            best = __fabsf(getPosY(i));
        }
    }
    switch (m_state) {
    // HYPOTHESIS: state 1 is a waiting state that does nothing here; an empty case is what the original switch needs
    case 1:
        break;
    case 2:
        m_swing = m_swing * (1.0f - deltaFrame * 0.25f);
        updateCalcPos(deltaFrame);
        m_swing = m_swing + m_swingSpeed * deltaFrame;
        if (m_pos[center].m_y > 0.0f) {
            m_state = 3;
            m_swingSpeed *= 0.85f;
        }
        break;
    case 3:
        m_swing = m_swing * (1.0f - deltaFrame * 0.25f);
        updateCalcPos(deltaFrame);
        m_swing = m_swing - m_swingSpeed * deltaFrame;
        if (m_pos[center].m_y < 0.0f) {
            m_state = 2;
            m_swingSpeed *= 0.85f;
        }
        break;
    }
}

void grEarthBranch::updateCalcPos(float deltaFrame) {
    for (u8 i = 0; i < 5; i++) {
        s16 phaseIndex = static_cast<s16>(16384.0f * m_phase[i]);
        float cosine = nw4r::math::CosFIdx(nw4r::math::U16ToF32(static_cast<u16>(phaseIndex)) * (1.0f / 256.0f));
        m_pos[i].m_y = m_pos[i].m_y + deltaFrame * (m_swing * cosine);
    }
    translateCollision();
}

void grEarthBranch::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_node[2];
                calcWorldCallBack->m_nodeCallbackDatas[1].m_nodeIndex = m_node[3];
                calcWorldCallBack->m_nodeCallbackDatas[2].m_nodeIndex = m_node[4];
                calcWorldCallBack->m_nodeCallbackDatas[3].m_nodeIndex = m_node[1];
                calcWorldCallBack->m_nodeCallbackDatas[4].m_nodeIndex = m_node[0];
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            calcWorldCallBack->m_nodeCallbackDatas[0].m_offsetPos = m_pos[2];
            calcWorldCallBack->m_nodeCallbackDatas[1].m_offsetPos = m_pos[3];
            calcWorldCallBack->m_nodeCallbackDatas[2].m_offsetPos = m_pos[4];
            calcWorldCallBack->m_nodeCallbackDatas[3].m_offsetPos = m_pos[1];
            calcWorldCallBack->m_nodeCallbackDatas[4].m_offsetPos = m_pos[0];
        }
    }
}

// The fighter that lands on the branch starts the swing: the node that is the nearest to the fighter is the center of the
// wave, and the nodes get the part of the wave by how far they are from it.
void grEarthBranch::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    m_joint = collisionJoint;
    m_landTimer = 5.0f;
    if (isFirstContact == true) {
        for (int i = 0; i < 5; i++) {
            m_pos[i].m_x = 0.0f;
            m_pos[i].m_y = 0.0f;
            m_pos[i].m_z = 0.0f;
            m_phase[i] = 0.0f;
        }
        Vec3f nodePos[5];
        Vec2f fighterPos;
        collStatus->getPos(&fighterPos);
        getNodePosition(&nodePos[0], 0, m_node[0]);
        getNodePosition(&nodePos[1], 0, m_node[1]);
        getNodePosition(&nodePos[2], 0, m_node[2]);
        getNodePosition(&nodePos[3], 0, m_node[3]);
        getNodePosition(&nodePos[4], 0, m_node[4]);
        int nearest = -1;
        float best = 1000000.0f;
        for (int i = 0; i < 5; i++) {
            float distance = __fabsf(fighterPos.m_x - nodePos[i].m_x);
            if (distance < best) {
                best = distance;
                nearest = i;
            }
        }
        if (nearest != -1) {
            m_posLeft = nodePos[0];
            m_posLeft.m_x -= 15.0f;
            m_posRight = nodePos[4];
            m_posRight.m_x += 15.0f;
            float leftLength = m_posLeft.m_x - nodePos[nearest].m_x;
            float rightLength = m_posRight.m_x - nodePos[nearest].m_x;
            for (u8 i = 0; i < 5; i++) {
                if (nearest == i) {
                    m_phase[i] = 0.0f;
                } else if (nearest < i) {
                    m_phase[i] = (nodePos[i].m_x - nodePos[nearest].m_x) / rightLength;
                } else if (nearest > i) {
                    m_phase[i] = (nodePos[i].m_x - nodePos[nearest].m_x) / leftLength;
                }
            }
            float rate = g_stGameFrame.m_frameDelta;
            m_swing = -3.5f * rate;
            m_state = 2;
            m_swingSpeed = 0.25f;
        }
    }
}

// The line of the collision follows the nodes: the joint is turned into a line of five points that are as high as the nodes
// of the branch.
// TODO(match): 6 words, registers only: m_lines and the pointer that walks over m_pos have r5 and r6 swapped. The pointer
// comes from strength reduction and is coloured before every named local, so the order of the declarations does not help.
void grEarthBranch::translateCollision() {
    if (m_joint == NULL) {
        return;
    }
    m_joint->m_0x49 = 3;
    if (m_joint->m_vtxDatas == NULL) {
        return;
    }
    if (m_joint == NULL) {
        return;
    }
    if (m_joint->m_lines == NULL) {
        return;
    }
    // The first vertex is the one of the left end of the line, the others are moved with the nodes.
    s16 index = m_joint->m_lineStart;
    u32 count = m_joint->m_lineLen;
    float top = 0.0f;
    grCollisionLine* lines = m_joint->m_lines;
    for (u32 i = 0; i != count; i++) {
        grCollisionLine* line = &lines[index];
        if (line == NULL) {
            return;
        }
        grCollData::VtxData* vtx = &m_joint->m_vtxDatas[static_cast<u16>(line->m_point0Index)];
        if (i == 0) {
            top = vtx->m_pos.m_y;
        } else {
            vtx->m_pos.m_y = top + m_pos[i - 1].m_y;
        }
        index = line->m_unk6;
        if (index < 0) {
            return;
        }
    }
}
