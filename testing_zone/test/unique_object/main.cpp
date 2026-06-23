// main.cpp
#include <dlfcn.h>
int main() {
    void *a = dlopen("./libA.so", RTLD_NOW|RTLD_LOCAL);
    void *b = dlopen("./libB.so", RTLD_NOW|RTLD_LOCAL);
    (void(*)())dlsym(a,"runA");
    (void(*)())dlsym(b,"runB");
}

