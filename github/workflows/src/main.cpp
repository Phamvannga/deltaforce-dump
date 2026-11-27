#include "offsets.hpp"
#include "memory.hpp"
#include <android/log.h>
#include <unistd.h>
#include <pthread.h>

#define LOG(...) __android_log_print(ANDROID_LOG_INFO,"deltaMenu",__VA_ARGS__)

static void* Thread(void*){
    LOG("loaded, waiting for libUE4.so");
    uintptr_t base = 0;
    while(!(base = GetModuleBase("libUE4.so"))) sleep(1);
    LOG("libUE4 base = %lx", base);
    while(true){
        uintptr_t GWorld = Read<uintptr_t>(base + Offsets::GWorld);
        if(GWorld) LOG("GWorld = %lx", GWorld);
        sleep(3);
    }
    return nullptr;
}

__attribute__((constructor)) void OnLoad(){
    pthread_t t; pthread_create(&t,nullptr,Thread,nullptr);
}
