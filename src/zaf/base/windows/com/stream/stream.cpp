#include <zaf/base/windows/com/stream/stream.h>
#include <Shlwapi.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/error/precondition_error.h>

namespace zaf {

Stream Stream::CreateFromFile(const std::filesystem::path& path, StreamAccessMode access_mode) {

    COMPtr<IStream> ptr;
    HRESULT hresult = SHCreateStreamOnFileEx(
        path.c_str(),
        static_cast<DWORD>(access_mode), 
        FILE_ATTRIBUTE_NORMAL, 
        FALSE, 
        nullptr, 
        ptr.Reset());

    ZAF_THROW_IF_COM_ERROR(hresult);
    return Stream::FromPtr(std::move(ptr));
}


Stream Stream::FromPtr(COMPtr<IStream> ptr) {
    ZAF_EXPECT(ptr);
    return Stream{ std::move(ptr) };
}


Stream::Stream(COMPtr<IStream> ptr) noexcept : ptr_(std::move(ptr)) {

}


const COMPtr<IStream>& Stream::Ptr() const noexcept {
    return ptr_;
}


StreamAccessMode Stream::AccessMode() const {

    STATSTG state{};
    HRESULT result = Ptr()->Stat(&state, STATFLAG_NONAME);
    ZAF_THROW_IF_COM_ERROR(result);
    return static_cast<StreamAccessMode>(state.grfMode);
}


bool Stream::CanRead() const {
    auto access_mode = AccessMode();
    return (access_mode == StreamAccessMode::Read) || (access_mode == StreamAccessMode::ReadWrite);
}


bool Stream::CanWrite() const {
    auto access_mode = AccessMode();
    return 
        (access_mode == StreamAccessMode::Write) || 
        (access_mode == StreamAccessMode::ReadWrite);
}


std::uint64_t Stream::Size() const {

    STATSTG state{};
    HRESULT result = Ptr()->Stat(&state, STATFLAG_NONAME);
    ZAF_THROW_IF_COM_ERROR(result);
    return state.cbSize.QuadPart;
}


std::uint64_t Stream::Position() const {
    return const_cast<Stream*>(this)->Seek(StreamSeekOrigin::Current, 0);
}


std::uint64_t Stream::Seek(StreamSeekOrigin origin, std::int64_t offset) {

    LARGE_INTEGER move;
    move.QuadPart = offset;

    ULARGE_INTEGER new_position{};
    HRESULT result = Ptr()->Seek(move, static_cast<DWORD>(origin), &new_position);

    ZAF_THROW_IF_COM_ERROR(result);
    return new_position.QuadPart;
}


std::size_t Stream::Read(std::size_t size, void* data) const {

    ZAF_EXPECT(data);

    ULONG read_size = 0;
    HRESULT result = Ptr()->Read(data, static_cast<ULONG>(size), &read_size);

    ZAF_THROW_IF_COM_ERROR(result);
    return read_size;
}


std::size_t Stream::Write(const void* data, std::size_t size) {

    ZAF_EXPECT(data);

    ULONG written_size = 0;
    HRESULT result = Ptr()->Write(data, static_cast<ULONG>(size), &written_size);

    ZAF_THROW_IF_COM_ERROR(result);
    return written_size;
}


Stream Stream::CloneAsView() const {

    COMPtr<IStream> new_stream;
    HRESULT hresult = Ptr()->Clone(new_stream.Reset());
    ZAF_THROW_IF_COM_ERROR(hresult);

    return Stream::FromPtr(std::move(new_stream));
}

}