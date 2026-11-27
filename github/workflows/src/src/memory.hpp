#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>

template<typename T> T Read(uintptr_t a){ return a ? *reinterpret_cast<T*>(a) : T{}; }
template<typename T> void Write(uintptr_t a, T v){ if(a) *reinterpret_cast<T*>(a)=v; }

inline uintptr_t GetModuleBase(const char* name){
    FILE* f = fopen("/proc/self/maps","r");
    if(!f) return 0;
    char line[512], path[256]; uintptr_t start=0;
    while(fgets(line,sizeof(line),f)){
        if(sscanf(line,"%lx-%*lx %*s %*s %*s %*s %255s",&start,path)==2){
            if(strstr(path,name)){ fclose(f); return start; }
        }
    }
    fclose(f); return 0;
}
