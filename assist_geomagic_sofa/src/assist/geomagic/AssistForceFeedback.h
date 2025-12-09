#pragma once

#include <math.h>
#include <assist/geomagic/GeomagicForceFeedback.h>
#include <sofa/component/haptics/LCPForceFeedback.h>
#include <assist/sofaplugin/AssistSofaObject.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::geomagic {

template<class DataTypes>
class AssistForceFeedback : public assist::sofaplugin::AssistSofaObject<sofa::component::haptics::LCPForceFeedback<DataTypes> >,
                            public core::TaskPolicy<> {
public:

    typedef typename DataTypes::VecCoord VecCoord;
    typedef typename DataTypes::VecDeriv VecDeriv;
    typedef typename DataTypes::MatrixDeriv MatrixDeriv;
    typedef typename DataTypes::Coord Coord;
    typedef typename DataTypes::Deriv Deriv;
    typedef sofa::component::haptics::LCPForceFeedback<DataTypes> PARENT;

    class SofaForceFeedback : public GeomagicForceFeedback {
    public:

        SofaForceFeedback(AssistForceFeedback * o) : m_owner(o) {}

        void computeForce(const assist::Vec3d & pos_state, const assist::Quat & ori_state, Vec3d & f) const override {
            m_owner->assist_computeForce_wrapper(pos_state,ori_state,f);
        }

    private:
        AssistForceFeedback * m_owner;
    };

    DataOut<SofaForceFeedback> d_accessor;

    SOFA_CLASS(SOFA_TEMPLATE(AssistForceFeedback,DataTypes),SOFA_TEMPLATE(assist::sofaplugin::AssistSofaObject,PARENT));

    AssistForceFeedback()
    : d_accessor(this->initDataOut(&d_accessor, SofaForceFeedback(this), "forceFeedback","Force Feedback"))
    {}

    inline void assist_computeForce_wrapper(const assist::Vec3d & pos_state, const assist::Quat & ori_state, Vec3d & f) {
        VecCoord state;
        state.resize(1);
        state[0].getCenter()[0] = pos_state[0];
        state[0].getCenter()[1] = pos_state[1];
        state[0].getCenter()[2] = pos_state[2];
        state[0].getOrientation()[0]  = ori_state[0];
        state[0].getOrientation()[1]  = ori_state[1];
        state[0].getOrientation()[2]  = ori_state[2];
        state[0].getOrientation()[3]  = ori_state[3];

        VecDeriv forces;
        forces.resize(1);

        sofa::component::haptics::LCPForceFeedback<DataTypes>::computeForce(state, forces);

        f[0] = forces[0][0];
        f[1] = forces[0][1];
        f[2] = forces[0][2];
    }

};

}
