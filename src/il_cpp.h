/*
 Copyright (c) 2005-2020 sdragonx (mail:sdragonx@foxmail.com)

 il_cpp.h

 2026-11-28 23:09:05

*/
#ifndef IL_CPP_H_20261128230905
#define IL_CPP_H_20261128230905

#include "il_core.h"

#include <vector>

template<typename T>
class slot_array
{
public:
    typedef T value_type;
    typedef T* pointer;

private:
    std::vector<T*> m_objects;

public:
    slot_array() :
        m_objects(1) { }

    // 申请索引
    ILuint allocate(ILsizei data = 0)
    {
        ILuint id;
        for (id = 1; id < m_objects.size(); ++id) {
            if (m_objects[id] == NULL) {
                break;
            }
        }

        // 添加索引
        if (id == m_objects.size()) {
            m_objects.push_back(NULL);
        }

        // 初始化
        pointer ptr = (pointer) ilAlloc(sizeof(value_type) + data);
        if (!ptr) {
            ilSetError(IL_ERROR_OUT_OF_MEMORY);
            return 0;
        }
        memset(ptr, 0, sizeof(value_type));

        m_objects[id] = ptr;

        return id;
    }

    // 删除索引
    ILboolean deallocate(ILuint id)
    {
        if (id < m_objects.size()) {
            if (m_objects[id]) {
                ilFree(m_objects[id]);
                m_objects[id] = NULL;
                return IL_TRUE;
            }
        }
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return IL_FALSE;
    }

    // 获取对象指针
    pointer address(ILuint id) const
    {
        if (id < m_objects.size() && m_objects[id]) {
            return m_objects[id];
        }
        ilSetError(IL_ERROR_INVALID_OBJECT);
        return NULL;
    }
};

#endif // IL_CPP_H_20261128230905
