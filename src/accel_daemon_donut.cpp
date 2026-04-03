#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android-base/logging.h>
#include <aidl/com/android/accel_donut/BnAccel.h>
#include "AcelerometroHAL.h"

using aidl::com::android::accel_donut::BnAccel;
using ndk::ScopedAStatus;

class AccelService : public BnAccel {
private:
    AcelerometroHAL* accel;
public:
    AccelService() {
        accel = new AcelerometroHAL();
        if (accel->init()) {
            LOG(INFO) << "HAL do Acelerômetro inicializada com sucesso.";
        } else {
            LOG(ERROR) << "Falha ao inicializar a HAL.";
        }
    }
    
    ~AccelService() {
        delete accel;
    }
    
    ScopedAStatus getAccelX(float* _aidl_return) override {
        if (accel) {
            IMUData data = accel->readAccel();
            LOG(INFO) << "Accel X: " << data.x;
            *_aidl_return = data.x;
        } else {
            *_aidl_return = 0.0f;
            LOG(ERROR) << "Falha ao ler aceleração X.";
        }
        return ScopedAStatus::ok();
    }
    
    ScopedAStatus getAccelY(float* _aidl_return) override {
        if (accel) {
            IMUData data = accel->readAccel();
            LOG(INFO) << "Accel Y: " << data.y;
            *_aidl_return = data.y;
        } else {
            *_aidl_return = 0.0f;
            LOG(ERROR) << "Falha ao ler aceleração Y.";
        }
        return ScopedAStatus::ok();
    }
    
    ScopedAStatus getAccelZ(float* _aidl_return) override {
        if (accel) {
            IMUData data = accel->readAccel();
            LOG(INFO) << "Accel Z: " << data.z;
            *_aidl_return = data.z;
        } else {
            *_aidl_return = 0.0f;
            LOG(ERROR) << "Falha ao ler aceleração Z.";
        }
        return ScopedAStatus::ok();
    }
};

int main() {
    android::base::InitLogging(nullptr, android::base::LogdLogger(android::base::SYSTEM));
    LOG(INFO) << "Iniciando o daemon do acelerômetro...";

    ABinderProcess_setThreadPoolMaxThreadCount(1);
    ABinderProcess_startThreadPool();

    std::shared_ptr<AccelService> service =
        ndk::SharedRefBase::make<AccelService>();
    
    binder_status_t status =
        AServiceManager_addService(service->asBinder().get(), "accel_donut");
    
    if (status != STATUS_OK) {
        LOG(ERROR) << "Falha ao registrar serviço!";
        return -1;
    }
    
    LOG(INFO) << "Serviço registrado como 'accel_donut'";
    ABinderProcess_joinThreadPool();
    return 0;
}
