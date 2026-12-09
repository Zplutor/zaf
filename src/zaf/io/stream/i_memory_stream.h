#pragma once

/**
@file
    Defines the `zaf::IMemoryStream` interface.
*/

#include <Objidl.h>

namespace zaf {

/**
The interface ID for `zaf::IMemoryStream`.
*/
constexpr GUID IID_IMemoryStream = {
    0x356c5d55, 0xbb00, 0x433f, { 0x89, 0xb, 0x72, 0xd8, 0x26, 0x43, 0xbd, 0xd0 } 
};


/**
Represents a stream whose underlying data is stored in memory.
*/
class IMemoryStream : public IStream {
public:
    /**
    Gets the buffer of the memory stream.

    @param buffer
        A pointer to a variable that receives the pointer to the constant buffer. Must not be null.

    @param size
        A pointer to a variable that receives the size of the buffer. Must not be null.

    @return
        `S_OK` if the buffer is successfully retrieved; otherwise, a failure code is returned.
    */
    virtual HRESULT STDMETHODCALLTYPE GetBuffer(LPCVOID* buffer, SIZE_T* size) = 0;
};

}