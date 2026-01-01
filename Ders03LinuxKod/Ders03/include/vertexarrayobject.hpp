#ifndef VertexArrayObject_hpp
#define VertexArrayObject_hpp


#include "vertexattributetype.hpp"

#include <vector>
namespace graf
{
    class VertexBuffer;
    class VertexArrayObject
    {
    public:
        void create();
        void bindVertexBuffer(VertexBuffer& vb);
        void addVertexAttribute(VertexAttributeType type);
        void activateAllAttributes();
        void bind();
        void unbind();
        void release();

    private:
        unsigned int  getAttributeTypeSize(VertexAttributeType type);
     
        std::vector<VertexAttributeType> m_attributes;
        unsigned int m_id;
        unsigned int m_stride;
    };
}
#endif