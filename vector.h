#ifndef _VECTOR_H_
#define _VECTOR_H_

template <typename T>
class vector {
    private:
        T *data;
        int size;
    public:
        vector(int Size);
        ~vector();
};

template <typename T>
vector<T>::vector(int Size)
{
    T *data = new T[Size];
    for (int i = 0; i<Size; i++) {
        data[i] = 0;
    }
}

#endif 