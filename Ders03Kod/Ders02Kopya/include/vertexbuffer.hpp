#ifndef VertexBuffer_hpp
#define VertexBuffer_hpp
namespace graf
{
    class VertexBuffer
    {
    public:
        void create(const void* data,unsigned int size);
        void bind();
        void unbind();
        void release();
    private:

        unsigned int m_id;
    };
}
#endif