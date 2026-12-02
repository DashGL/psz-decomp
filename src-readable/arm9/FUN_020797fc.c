// FUN_020797fc - readable. matched: src/arm9/FUN_020797fc.c
/* Destruct a quest resource loader by unloading active data and deleting its heap allocator. */
#include <psz_gameplay_v4.h>

QuestResLoader *QuestResLoader_Dtor(QuestResLoader *loader)
{
    QuestResLoader_Unload(loader);
    if (loader->allocator) {
        if (loader->allocator) {
            Gp4VtblObj *alloc = loader->allocator;
            alloc->vtable[1](alloc);
        }
        loader->allocator = 0;
    }
    return loader;
}
