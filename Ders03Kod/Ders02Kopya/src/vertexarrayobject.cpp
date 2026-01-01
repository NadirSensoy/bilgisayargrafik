#include "vertexarrayobject.hpp"
#include "vertexbuffer.hpp"
#include "glad/glad.h"
namespace graf
{
    void VertexArrayObject::create()
    {
        glGenVertexArrays(1,&m_id);
        m_stride=0;
        bind();
    }
    void VertexArrayObject::bindVertexBuffer(VertexBuffer&vb)
    {
        bind();
        vb.bind();

    }
    void VertexArrayObject::addVertexAttribute(VertexAttributeType type)
    {
        m_attributes.push_back(type);
        m_stride+=getAttributeTypeSize(type);
    }
    void VertexArrayObject::activateAllAttributes()
    {
        unsigned int offset=0;
        for(int index=0;index<m_attributes.size();index++)
        {
            unsigned int offsetIncrease =0;
            unsigned int count=0;
            offsetIncrease = getAttributeTypeSize(m_attributes[index]);
            count = offsetIncrease/4;
          
            glVertexAttribPointer(index,count,GL_FLOAT,GL_FALSE,m_stride,(void*)offset);
            glEnableVertexAttribArray(index); 
            offset+=offsetIncrease;
        }
    }
    unsigned int VertexArrayObject::getAttributeTypeSize(VertexAttributeType type)
    {
        unsigned int size=0;
        switch (type)
        {
        case VertexAttributeType::Position:
        case VertexAttributeType::Normal:
            size=sizeof(float)*3;
            break;
        case VertexAttributeType::Color:
            size=sizeof(float)*4;
            break;
        }
        return size;
    }
    void VertexArrayObject::bind()
    {
        glBindVertexArray(m_id);
    }
    void VertexArrayObject::unbind()
    {
        glBindVertexArray(0);
    }  
    void VertexArrayObject::release()
    {
        glDeleteVertexArrays(1,&m_id);
    }    
}