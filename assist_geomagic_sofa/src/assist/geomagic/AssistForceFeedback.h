#pragma once

#include <math.h>
#include <assist/geomagic/GeomagicForceFeedback.h>
#include <sofa/component/haptics/LCPForceFeedback.h>
#include <assist/sofaplugin/AssistSofaObject.h>

namespace assist::geomagic {

template<class DataTypes>
class AssistForceFeedback : public assist::sofaplugin::AssistSofaObject<sofa::component::haptics::LCPForceFeedback<DataTypes> > {
public:

    typedef sofa::component::haptics::LCPForceFeedback<DataTypes> PARENT;

    class SofaForceFeedback : public GeomagicForceFeedback {
    public:

        SofaForceFeedback(AssistForceFeedback * o) : m_owner(o) {}

        void computeForce(double & fx,double & fy,double & fz) override {
            m_owner->computeForce(fx,fy,fz);
        }

    private:
        AssistForceFeedback * m_owner;
    };

    DataOut<SofaForceFeedback> d_accessor;

    SOFA_CLASS(SOFA_TEMPLATE(AssistForceFeedback,DataTypes),SOFA_TEMPLATE(assist::sofaplugin::AssistSofaObject,PARENT));

    AssistForceFeedback()
    : d_accessor(this->initDataOut(&d_accessor, SofaForceFeedback(this), "forceFeedback","Force Feedback"))
    {}

    void computeForce(double & fx,double & fy,double & fz) {
        std::cout << "TODO COMPUTE FORCE" << std::endl;
//        sofa::component::haptics::LCPForceFeedback::computeForce(const  VecCoord& state,  VecDeriv& forces) override;
    }



};

}
