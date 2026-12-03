#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/base/flags_enum.h>
#include <zaf/base/windows/com_ptr.h>
#include <zaf/graphic/wic/bitmap_source.h>

namespace zaf::wic {

class Palette;

class Bitmap : public BitmapSource {
public:
    class Lock {
    public:
        explicit Lock(COMPtr<IWICBitmapLock> ptr) : ptr_(std::move(ptr)) {
            ZAF_EXPECT(ptr_);
        }

        const COMPtr<IWICBitmapLock>& Ptr() const noexcept {
            return ptr_;
        }

        Size GetSize() const;

        std::uint32_t GetStride() const;

        void GetDataPointer(std::uint8_t*& data_pointer, std::size_t& data_size) const;

    private:
        COMPtr<IWICBitmapLock> ptr_;
    };

    enum LockFlag {
        Read = WICBitmapLockRead,
        Write = WICBitmapLockWrite,
    };

public:
    explicit Bitmap(COMPtr<IWICBitmap> ptr) : BitmapSource(ptr), inner_(std::move(ptr)) {
        ZAF_EXPECT(inner_);
    }
    
    void SetResolution(double x, double y);

    void SetPalette(const Palette& palette);

    Lock GetLock(const Rect& rect, LockFlag flags);

    const COMPtr<IWICBitmap>& Inner() const noexcept {
        return inner_;
    }

private:
    COMPtr<IWICBitmap> inner_;
};


ZAF_ENABLE_FLAGS_ENUM(Bitmap::LockFlag);

}