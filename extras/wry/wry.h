#ifndef WRY_AMALGAM_H_
#define WRY_AMALGAM_H_
#ifndef GPUI_INCLUDE_PRIVATE_API
#define GPUI_INCLUDE_PRIVATE_API 0
#endif
#ifndef GPUI_BASE_H_
#define GPUI_BASE_H_
#line 1 "src/base.h"

#ifndef UNICODE
#define UNICODE
#endif

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <algorithm>
#include <utility>

#if defined(__EMSCRIPTEN__)
#define GPUI_OS_WINDOWS 0
#define GPUI_OS_LINUX 0
#define GPUI_OS_MAC 0
#define GPUI_OS_IOS 0
#define GPUI_OS_ANDROID 0
#define GPUI_OS_WASM 1
#elif defined(_WIN32)
#define GPUI_OS_WINDOWS 1
#define GPUI_OS_LINUX 0
#define GPUI_OS_MAC 0
#define GPUI_OS_IOS 0
#define GPUI_OS_ANDROID 0
#define GPUI_OS_WASM 0
#elif defined(__ANDROID__)
#define GPUI_OS_WINDOWS 0
#define GPUI_OS_LINUX 0
#define GPUI_OS_MAC 0
#define GPUI_OS_IOS 0
#define GPUI_OS_ANDROID 1
#define GPUI_OS_WASM 0
#elif defined(__APPLE__) && \
    defined(__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__)
#define GPUI_OS_WINDOWS 0
#define GPUI_OS_LINUX 0
#define GPUI_OS_MAC 0
#define GPUI_OS_IOS 1
#define GPUI_OS_ANDROID 0
#define GPUI_OS_WASM 0
#elif defined(__APPLE__)
#define GPUI_OS_WINDOWS 0
#define GPUI_OS_LINUX 0
#define GPUI_OS_MAC 1
#define GPUI_OS_IOS 0
#define GPUI_OS_ANDROID 0
#define GPUI_OS_WASM 0
#elif defined(__linux__)
#define GPUI_OS_WINDOWS 0
#define GPUI_OS_LINUX 1
#define GPUI_OS_MAC 0
#define GPUI_OS_IOS 0
#define GPUI_OS_ANDROID 0
#define GPUI_OS_WASM 0
#else
#error "unsupported platform"
#endif

#define GPUI_OS_POSIX (!GPUI_OS_WINDOWS)

#define GPUI_HAVE_MACH_TASK_INFO (GPUI_OS_MAC || GPUI_OS_IOS)

#if GPUI_OS_WINDOWS
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <windowsx.h>

#include <unknwn.h>
#else
#include <pthread.h>
#include <limits.h>
#endif

namespace base {

template <typename T, size_t N>
char (&DimofSizeHelper(T (&array)[N]) noexcept)[N];
#ifndef dimof
#define dimof(array) (sizeof(::base::DimofSizeHelper(array)))
#endif
#ifndef dimofi
#define dimofi(array) ((int)sizeof(::base::DimofSizeHelper(array)))
#endif

enum : uint16_t {
    kMaxPath = 1024
};

struct Arena;

struct Str {
    char* s;
    int len;

    constexpr Str() noexcept : s(nullptr), len(0) {}

    explicit Str(const char* s_) : s((char*)s_), len(0) {
        len = s_ ? (int)strlen(s_) : 0;
    }
    constexpr explicit Str(const char* s_, int len_) noexcept
        : s((char*)s_), len(len_) {}
    explicit Str(char* s_) : s(s_), len(0) { len = s ? (int)strlen(s) : 0; }
    constexpr explicit Str(char* s_, int len_) noexcept : s(s_), len(len_) {}

    explicit operator bool() const { return len > 0 && s; }
};

constexpr int len(Str s) noexcept {
    return s.len;
}

constexpr int len(const Str* s) noexcept {
    return s->len;
}

float StrToFloatUnchecked(Str s);

void log(Str s);

using PanicHook = void (*)(const char* msg);

PanicHook SetPanicHook(PanicHook hook);
void Panic(const char* msg);

using TempStr = Str;

#define StrL(lit) ::base::Str{(char*)(lit), dimofi(lit) - 1}

TempStr AllocStrTemp(int size);
TempStr StrDupTemp(Str s);
TempStr ReadBoundedFileTemp(Str path, int limit);

FILE* PlatFileOpen(Str path, const char* mode);
FILE* PlatFileOpenRegular(Str path);
bool PlatFileRemove(Str path);

bool PlatFileRename(Str from, Str to);

#if GPUI_OS_WINDOWS
WCHAR* ToCWstrTemp(Str s);
#endif

uint64_t PlatPageSize();
uint64_t PlatLargePageSize();

uint64_t PlatArenaReserveSize();

uint64_t PlatArenaSmallReserveSize();
void* PlatMemReserve(uint64_t size);

bool PlatMemCommit(void* base, uint64_t size, bool largePages);
bool PlatMemCommitPages(void* base, uint64_t size, bool largePages);
void* PlatMemReserveCommit(uint64_t size, bool largePages);
void PlatMemRelease(void* base, uint64_t size);

int StrCmpI(const char* a, const char* b);
int StrCmpNI(const char* a, const char* b, int n);

int StrCopyCapped(char* dst, int cap, Str src);

void StrCopyZ(char* dst, int cap, const char* src);

bool PlatDirExists(const char* path);
bool PlatFileExists(const char* path);
bool PlatFileIsRegular(const char* path);
void PlatGetCwd(char* out, int cap);
bool PlatCanonicalPath(const char* path, char* out, int cap);
void PlatGetExeDir(char* out, int cap);

bool PlatGetExePath(char* out, int cap);

void PlatExeDirFromExePath(char* out, int cap);

void PlatDirNameInPlace(char* path);

bool PlatProcSelfExePath(char* out, int cap);

bool PlatDisclaimSpeechResponsibility(int argc, char** argv, int* status);

bool PlatFileIsExecutable(const char* path);

bool PlatMakeExecutable(const char* path);

bool PlatVisitEnv(void (*visit)(Str name, Str value, void* user), void* user);

struct DirEntry {
    char name[260] = {};
    bool isDir = false;
    bool isFile = false;
    bool isSymlink = false;
    uint64_t size = 0;
    uint64_t modified = 0;
};

int PlatListDir(const char* dir, DirEntry* out, int max,
                bool* failed = nullptr);
int PlatCoreCount();
bool PlatSelfUsage(uint64_t* cpu100ns, uint64_t* memBytes);

struct PlatFacts {
    char pathSep = '/';
    bool pathsCaseFold = false;
    bool isWindows = false;
    bool isMac = false;

    bool secondaryIsCommand = false;

    bool kbdApple = false;

    bool wordDeleteStopsAtWhitespace = true;

    bool plainVerticalMoveReachesEdge = false;

    bool showsWindowControls = true;

    bool titleBarCloseIsElement = false;

    float caretWidth = 1.f;

    bool scrollBounce = false;

    bool cleanOnEscape = true;

    bool scrollBounceTouch = false;

    bool overscrollPhaselessStops = false;

    bool autoHideScrollbars = true;
    const char* monoFontName = "DejaVu Sans Mono";
    const char* monoFontAlternates[4] = {"Noto Sans Mono", "Liberation Mono",
                                         "Ubuntu Mono", nullptr};

    const char* shellDataDir = "/.local/share";

    const char* shellPlatformName = "linux";

    bool blockSelectUsesControl = false;

    bool scrollGestureLocks = true;

    bool asyncIo = false;

    float windowShadowSize = 0.f;

    uint64_t arenaReserveSize = 64ull * 1024ull * 1024ull;
    uint64_t arenaSmallReserveSize = 64ull * 1024ull * 1024ull;

    bool (*exePath)(char* out, int cap) = nullptr;

    bool (*disclaimSpeechResponsibility)(int argc, char** argv,
                                         int* status) = nullptr;
};
extern const PlatFacts kPlatFacts;

char PlatPathSep();
bool PlatPathsCaseFold();
bool PlatIsWindows();
bool PlatIsMac();
bool PlatSecondaryIsCommand();
bool PlatKbdApple();
bool PlatWordDeleteStopsAtWhitespace();
bool PlatPlainVerticalMoveReachesEdge();
bool PlatShowsWindowControls();
bool PlatTitleBarCloseIsElement();
float PlatCaretWidth();
bool PlatScrollBounce();
bool PlatCleanOnEscape();
bool PlatScrollBounceTouch();
bool PlatOverscrollPhaselessStops();
const char* PlatMonoFontName();
const char* const* PlatMonoFontAlternates();
const char* PlatShellDataDir();
const char* PlatShellPlatformName();
bool PlatBlockSelectUsesControl();
bool PlatScrollGestureLocks();
bool PlatAsyncIo();
float PlatWindowShadowSize();

void* AllocZero(int count, int size);

template <typename T>
inline T* AllocArray(int n) {
    return (T*)AllocZero(n, (int)sizeof(T));
}

template <typename T>
inline void ZeroStruct(T* s) {
    memset((void*)s, 0, sizeof(T));
}

constexpr int ClampI(int x, int lo, int hi) {
    if (x < lo) x = lo;
    if (x > hi) x = hi;
    return x;
}
constexpr float ClampF(float x, float lo, float hi) {
    if (x < lo) x = lo;
    if (x > hi) x = hi;
    return x;
}
constexpr double ClampD(double x, double lo, double hi) {
    if (x < lo) x = lo;
    if (x > hi) x = hi;
    return x;
}

struct Func0 {

    static constexpr uintptr_t kFuncNoArg = ~(uintptr_t)1;

    void* fn = nullptr;
    uintptr_t userData = 0;

    Func0() = default;

    bool IsValid() const { return fn != nullptr; }
    void Call() const {
        if (!fn) {
            return;
        }
        if (userData == kFuncNoArg) {
            auto func = (void (*)())fn;
            func();
            return;
        }
        auto func = (void (*)(uintptr_t))fn;
        func(userData);
    }
};

template <typename T>
Func0 MkFunc0(void (*fn)(T*), T* d) {
    auto res = Func0{};
    res.fn = (void*)fn;
    res.userData = (uintptr_t)d;
    return res;
}

inline Func0 MkFunc0Void(void (*fn)()) {
    auto res = Func0{};
    res.fn = (void*)fn;
    res.userData = Func0::kFuncNoArg;
    return res;
}

template <typename T>
struct Func1 {
    static constexpr uintptr_t kDropsArgBit = 1;
    static constexpr uintptr_t kFuncNoArg = Func0::kFuncNoArg;

    void* fn = nullptr;
    uintptr_t userData = 0;

    Func1() = default;
    Func1(const Func0& that) {
        this->fn = that.fn;
        this->SetData(that.userData, true);
    }

    void SetData(uintptr_t d, bool dropsArg) {
        userData = d | (dropsArg ? kDropsArgBit : 0);
    }
    bool IsValid() const { return fn != nullptr; }
    void Call(T arg) const {
        if (!fn) {
            return;
        }
        uintptr_t d = userData & ~kDropsArgBit;
        if (userData & kDropsArgBit) {
            if (d == kFuncNoArg) {
                auto func = (void (*)())fn;
                func();
            } else {
                auto func = (void (*)(uintptr_t))fn;
                func(d);
            }
            return;
        }
        if (d == kFuncNoArg) {
            auto func = (void (*)(T))fn;
            func(arg);
            return;
        }
        auto func = (void (*)(uintptr_t, T))fn;
        func(d, arg);
    }
};

template <typename T1, typename T2>
Func1<T2> MkFunc1(void (*fn)(T1*, T2), T1* d) {
    auto res = Func1<T2>{};
    res.fn = (void*)fn;
    res.SetData((uintptr_t)d, false);
    return res;
}

template <typename T2>
Func1<T2> MkFunc1Void(void (*fn)(T2)) {
    auto res = Func1<T2>{};
    res.fn = (void*)fn;
    res.SetData(Func1<T2>::kFuncNoArg, false);
    return res;
}

struct Mutex {
#if GPUI_OS_WINDOWS
    SRWLOCK lock = SRWLOCK_INIT;
    void Lock() { AcquireSRWLockExclusive(&lock); }
    void Unlock() { ReleaseSRWLockExclusive(&lock); }
#else
    pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    void Lock() { pthread_mutex_lock(&lock); }
    void Unlock() { pthread_mutex_unlock(&lock); }
#endif
    Mutex() = default;
    ~Mutex() = default;
};

struct CondVar {
#if GPUI_OS_WINDOWS
    CONDITION_VARIABLE cv = CONDITION_VARIABLE_INIT;
    void Wait(Mutex* m, int timeoutMs) {
        DWORD t = timeoutMs < 0 ? INFINITE : (DWORD)timeoutMs;
        SleepConditionVariableSRW(&cv, &m->lock, t, 0);
    }
    void WakeOne() { WakeConditionVariable(&cv); }
    void WakeAll() { WakeAllConditionVariable(&cv); }
#else
    pthread_cond_t cv = PTHREAD_COND_INITIALIZER;
    void Wait(Mutex* m, int timeoutMs);
    void WakeOne() { pthread_cond_signal(&cv); }
    void WakeAll() { pthread_cond_broadcast(&cv); }
#endif
    CondVar() = default;
    ~CondVar() = default;
};

#if GPUI_OS_WINDOWS

template <typename First, typename... Rest, typename Self>
HRESULT ComQueryInterface(Self* self, REFIID riid, void** ppv) {
    if (!ppv) {
        return E_POINTER;
    }
    *ppv = nullptr;
    if (riid == __uuidof(IUnknown)) {
        *ppv = static_cast<First*>(self);
    }
    ((!*ppv && riid == __uuidof(Rest) ? (void)(*ppv = static_cast<Rest*>(self))
                                      : (void)0),
     ...);
    if (!*ppv && riid == __uuidof(First)) {
        *ppv = static_cast<First*>(self);
    }
    if (!*ppv) {
        return E_NOINTERFACE;
    }
    self->AddRef();
    return S_OK;
}

template <typename... Is>
struct ComObject : Is... {
    LONG refs = 1;

    virtual ~ComObject() = default;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        return ComQueryInterface<Is...>(this, riid, ppv);
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return (ULONG)InterlockedIncrement(&refs);
    }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG left = InterlockedDecrement(&refs);
        if (left == 0) {
            delete this;
        }
        return (ULONG)left;
    }
};
#endif

bool PlatThreadRun(Func0 f);
uint64_t PlatThreadId();
uint64_t PlatProcessId();
void PlatSleepMs(int ms);

static const uint64_t kArenaHeaderSize = 256;

struct Arena {
    Arena* prev;
    Arena* current;
    uint64_t flags;
    uint64_t commitChunkSize;
    uint64_t reserveChunkSize;
    uint64_t basePos;
    uint64_t pos;
    uint64_t committed;
    uint64_t reserved;
    const char* allocationSiteFile;
    int allocationSiteLine;
    const char* name;
    bool usesExternalBuffer;
    Mutex lock;
    uint64_t nAllocsSinceReset;

    void* Alloc(int size);
    void Reset();
    void* Push(uint64_t size, uint64_t align = 8, bool zero = true);
    void PopTo(uint64_t pos);

    Arena() = delete;
    ~Arena() = delete;
};

Arena* ArenaNew();

Arena* ArenaNewSmall();
void ArenaDelete(Arena* arena);

uint64_t ArenaUsed(Arena* arena);

int VarintSize(uint32_t v);
int VarintPut(char* dst, uint32_t v);
int VarintGet(const char* src, uint32_t* out);

using ArenaStr = uint32_t;

constexpr ArenaStr kArenaStrNone = 0;

constexpr bool ArenaStrIsSet(ArenaStr s) {
    return s != kArenaStrNone;
}

ArenaStr ArenaStrDup(Arena* a, Str src);
uint32_t ArenaStrLen(Arena* a, ArenaStr s);

ArenaStr ArenaStrAppend(Arena* a, ArenaStr s, Str more);
Str ArenaStrGet(Arena* a, ArenaStr s);

constexpr uint32_t kArenaPtrNone = 0;

uint32_t ArenaOffsetOf(Arena* a, const void* p);

inline void* ArenaAtOffset(Arena* a, uint32_t off) {
    if (off == kArenaPtrNone || !a) {
        return nullptr;
    }
    Arena* node = a->current;
    if (node && node->basePos <= (uint64_t)off) {
        return (char*)node + ((uint64_t)off - node->basePos);
    }
    while (node && node->basePos > (uint64_t)off) {
        node = node->prev;
    }
    return node ? (char*)node + ((uint64_t)off - node->basePos) : nullptr;
}

template <typename T>
struct ArenaPtr {
    uint32_t off = kArenaPtrNone;

    bool IsSet() const { return off != kArenaPtrNone; }
    bool operator==(const ArenaPtr<T>& o) const { return off == o.off; }
    bool operator!=(const ArenaPtr<T>& o) const { return off != o.off; }
};

template <typename T>
ArenaPtr<T> ArenaPtrOf(Arena* a, const T* p) {
    return ArenaPtr<T>{ArenaOffsetOf(a, p)};
}

template <typename T>
T* ArenaPtrGet(Arena* a, ArenaPtr<T> p) {
    return (T*)ArenaAtOffset(a, p.off);
}

Arena* GetTempArena();
void ResetTempArena();
void DestroyTempArena();

void* Alloc(struct Arena* arena, int size);
void Free(struct Arena* arena, void* mem);

template <typename T, typename... Args>
T* ArenaNew(Arena* arena, Args&&... args) {
    void* mem = Alloc(arena, (int)sizeof(T));
    return new (mem) T(std::forward<Args>(args)...);
}

#if GPUI_OS_WINDOWS
#define GPUI_NOINLINE __declspec(noinline)
#else
#define GPUI_NOINLINE __attribute__((noinline))
#endif

void* ArenaVecAlloc(struct Arena* a, int count, int elSize, int align,
                    int hdrSize = 0);

GPUI_NOINLINE bool VecRealloc(struct Arena* a, void** els, int len, int* cap,
                              int newCap, int elSize);

inline int VecNextCap(int cap, int wanted, int elSize) {
    if (cap == 0) {
        int floorCap = elSize == 1 ? 8 : elSize <= 1024 ? 4 : 1;
        return std::max(floorCap, wanted);
    }
    return std::max(cap * 2, wanted);
}

inline int VecAbsCap(int cap) {
    return cap < 0 ? -cap : cap;
}

#if defined(DEBUG)
int VecDbgBirth(const char* file, int line, const char* func, char kind,
                int elSize) noexcept;
void VecDbgGrow(int id, int len, int oldCap, int needed, int newCap) noexcept;
void VecDbgSegment(int id, int len, int want, int lastSegCap, int newSegCap,
                   int totalCap, bool reused) noexcept;
void VecDbgDeath(int id, int len, int cap) noexcept;
void VecDbgArenaDeath(int id, int len, int totalCap, int segCount) noexcept;

#define GPUI_VEC_DBG_ARGS0                                            \
    const char *dbgF = __builtin_FILE(), int dbgL = __builtin_LINE(), \
               const char *dbgFn = __builtin_FUNCTION()
#define GPUI_VEC_DBG_ARGS , GPUI_VEC_DBG_ARGS0
#define GPUI_VEC_DBG_INIT(kind) \
    : dbgId(VecDbgBirth(dbgF, dbgL, dbgFn, kind, (int)sizeof(T)))
#else
#define GPUI_VEC_DBG_ARGS0
#define GPUI_VEC_DBG_ARGS
#define GPUI_VEC_DBG_INIT(kind)
#endif

template <typename T>
struct Vec;

template <typename T>
struct VecIdentity {
    using type = T;
};
template <typename T>
using VecIdentityT = typename VecIdentity<T>::type;

#if defined(__GNUC__) || defined(__clang__)

struct __attribute__((__may_alias__)) VecNonTemplated {
#else
struct VecNonTemplated {
#endif
    int len;
    int cap;
    void* els;
};

bool VecReserveNT(Arena* arena, VecNonTemplated* v, int elSize, int wantedSize);
void* VecInsertSpaceNT(VecNonTemplated* v, int elSize, int idx, int count);
bool VecResizeNT(VecNonTemplated* v, int elSize, int newSize);
void VecRemoveAtNT(VecNonTemplated* v, int elSize, int idx, int count);
void VecRemoveAtFastNT(VecNonTemplated* v, int elSize, int idx);
void VecFreeElementsNT(VecNonTemplated* v);
void VecClearNT(VecNonTemplated* v, int elSize);
void* VecTakeNT(VecNonTemplated* v, int elSize);
void VecCopyFromNT(VecNonTemplated* v, int elSize, int srcLen,
                   const void* srcEls, bool zeroTail);

template <typename T>
VecNonTemplated* VecNT(Vec<T>& v);

template <typename T>
struct Vec {
    int len = 0;

    int cap = 0;
    T* els = nullptr;
#if defined(DEBUG)
    int dbgId = 0;
#endif

    explicit Vec(GPUI_VEC_DBG_ARGS0) noexcept GPUI_VEC_DBG_INIT('V') {}

    Vec(const Vec& other GPUI_VEC_DBG_ARGS) GPUI_VEC_DBG_INIT('V') {
        VecCopyFromNT(VecNT(*this), (int)sizeof(T), other.len,
                      (const void*)other.els, false);
    }

    Vec& operator=(const Vec& other) {
        if (this == &other) {
            return *this;
        }
        VecReset(*this);
        VecCopyFromNT(VecNT(*this), (int)sizeof(T), other.len,
                      (const void*)other.els, true);
        return *this;
    }

    Vec(Vec&& other GPUI_VEC_DBG_ARGS) noexcept GPUI_VEC_DBG_INIT('V') {
        MoveFrom(other);
    }

    Vec& operator=(Vec&& other) noexcept {
        if (this != &other) {
            VecReset(*this);
            MoveFrom(other);
        }
        return *this;
    }

    ~Vec() {
#if defined(DEBUG)
        VecDbgDeath(dbgId, len, VecAbsCap(cap));
#endif
        VecReset(*this);
    }

    T& operator[](int idx) const { return els[idx]; }

    using iterator = T*;
    using const_iterator = const T*;
    iterator begin() { return els; }
    const_iterator begin() const { return els; }
    iterator end() { return els ? els + len : nullptr; }
    const_iterator end() const { return els ? els + len : nullptr; }

    void MoveFrom(Vec& other) noexcept {
        if (other.cap < 0) {
            VecCopyFromNT(VecNT(*this), (int)sizeof(T), other.len,
                          (const void*)other.els, false);
            other.len = 0;
            return;
        }
        len = other.len;
        cap = other.cap;
        els = other.els;
        other.len = 0;
        other.cap = 0;
        other.els = nullptr;
    }
};

static_assert(offsetof(Vec<char>, len) == offsetof(VecNonTemplated, len));
static_assert(offsetof(Vec<char>, cap) == offsetof(VecNonTemplated, cap));
static_assert(offsetof(Vec<char>, els) == offsetof(VecNonTemplated, els));
static_assert(offsetof(Vec<double>, els) == offsetof(VecNonTemplated, els));
#if !defined(DEBUG)
static_assert(sizeof(Vec<char>) == sizeof(VecNonTemplated));
static_assert(sizeof(Vec<double>) == sizeof(VecNonTemplated));
#endif

template <typename T>
VecNonTemplated* VecNT(Vec<T>& v) {
    return (VecNonTemplated*)&v;
}

template <typename T>
inline int len(const Vec<T>& v) {
    return v.len;
}
template <typename T>
inline int len(const Vec<T>* v) {
    return v->len;
}

template <typename T>
auto VecReserve(Arena* arena, T& v, int n) -> decltype(v.els) {
    static_assert(offsetof(T, len) == offsetof(VecNonTemplated, len));
    static_assert(offsetof(T, cap) == offsetof(VecNonTemplated, cap));
    static_assert(offsetof(T, els) == offsetof(VecNonTemplated, els));
    if (!VecReserveNT(arena, (VecNonTemplated*)&v, (int)sizeof(*v.els), n)) {
        return nullptr;
    }
    return v.els;
}

template <typename T, int N>
inline void VecUseExternalBuffer(Vec<T>& v, T (&buf)[N]) {
    v.els = buf;
    v.cap = -N;
    v.len = 0;
}

template <typename T>
inline T* VecReserve(Vec<T>& v, int n) {
#if defined(DEBUG)
    int curCap = VecAbsCap(v.cap);
    if (n > curCap) {
        VecDbgGrow(v.dbgId, len(v), curCap, n,
                   VecNextCap(curCap, n, (int)sizeof(T)));
    }
#endif
    return VecReserve(nullptr, v, n);
}

template <typename T>
T* VecInsertSpace(Vec<T>& v, int idx, int count) {
    return (T*)VecInsertSpaceNT(VecNT(v), (int)sizeof(T), idx, count);
}

template <typename T>
bool VecResize(Vec<T>& v, int newSize) {
    return VecResizeNT(VecNT(v), (int)sizeof(T), newSize);
}

template <typename T>
void VecClear(Vec<T>& v) {
    VecClearNT(VecNT(v), (int)sizeof(T));
}

template <typename T>
void VecReset(Vec<T>& v) {
    VecFreeElementsNT(VecNT(v));
}

template <typename T>
T* VecTake(Vec<T>& v) {
    return (T*)VecTakeNT(VecNT(v), (int)sizeof(T));
}

template <typename T>
bool VecAppend(Vec<T>& v, const VecIdentityT<T>& el) {
    return VecInsertAt(v, len(v), el);
}

template <typename T>
bool VecAppendVec(Vec<T>& v, const Vec<T>& other) {
    return VecAppendN(v, other.els, len(other));
}

template <typename T>
bool VecAppendN(Vec<T>& v, const T* src, int count) {
    if (count == 0) {
        return true;
    }
    T* dst = VecInsertSpace(v, len(v), count);
    if (!dst) {
        return false;
    }
    memcpy((void*)dst, (const void*)src, (size_t)count * sizeof(T));
    return true;
}

template <typename T>
T* VecAppendBlanks(Vec<T>& v, int count) {
    return VecInsertSpace(v, len(v), count);
}

template <typename T>
bool VecInsertAt(Vec<T>& v, int idx, const VecIdentityT<T>& el) {
    T* p = VecInsertSpace(v, idx, 1);
    if (!p) {
        return false;
    }
    p[0] = el;
    return true;
}

template <typename T, typename E>
bool VecPush(Arena* arena, T& v, E el) {
    if (!VecReserve(arena, v, v.len + 1)) {
        return false;
    }
    v.els[v.len++] = el;
    return true;
}

template <typename T>
void VecRemoveAtN(Vec<T>& v, int idx, int count) {
    VecRemoveAtNT(VecNT(v), (int)sizeof(T), idx, count);
}

template <typename T>
void VecRemoveAt(Vec<T>& v, int idx) {
    VecRemoveAtN(v, idx, 1);
}

template <typename T>
T VecPopAt(Vec<T>& v, int idx) {
    T el = v.els[idx];
    VecRemoveAt(v, idx);
    return el;
}

template <typename T>
void VecRemoveAtFast(Vec<T>& v, int idx) {
    VecRemoveAtFastNT(VecNT(v), (int)sizeof(T), idx);
}

template <typename T>
void VecRemoveLast(Vec<T>& v) {
    if (len(v) > 0) {
        VecRemoveAt(v, len(v) - 1);
    }
}

template <typename T>
T VecPop(Vec<T>& v) {
    T el = v.els[len(v) - 1];
    VecRemoveAtFast(v, len(v) - 1);
    return el;
}

template <typename T>
int VecRemove(Vec<T>& v, const T& el) {
    int i = VecFind(v, el);
    if (i >= 0) {
        VecRemoveAt(v, i);
    }
    return i;
}

template <typename T>
bool VecIsValidIndex(const Vec<T>& v, int idx) {
    return idx >= 0 && idx < len(v);
}

template <typename T>
T& VecLast(const Vec<T>& v) {
    return v.els[len(v) - 1];
}

template <typename T>
int VecFind(const Vec<T>& v, const T& el, int startAt = 0) {
    for (int i = startAt; i < len(v); i++) {
        if (v.els[i] == el) {
            return i;
        }
    }
    return -1;
}

template <typename T>
bool VecContains(const Vec<T>& v, const T& el) {
    return VecFind(v, el) >= 0;
}

template <typename T>
struct ArenaVecSegment {
    ArenaPtr<ArenaVecSegment<T>> next;
    int base;
    int len;
    int cap;

    static constexpr int HeaderSize() {
        return ((int)sizeof(ArenaVecSegment<T>) + (int)alignof(T) - 1) &
               ~((int)alignof(T) - 1);
    }

    T* Els() const { return (T*)((char*)(void*)this + HeaderSize()); }
};

constexpr int kArenaVecCap0 = 4;
constexpr int kArenaVecCap1 = 16;
constexpr int kArenaVecCap2 = 64;
constexpr int kArenaVecBytes0 = 64;
constexpr int kArenaVecBytes1 = 256;
constexpr int kArenaVecBytes2 = 1024;

template <typename T>
struct ArenaVec {
    using Segment = ArenaVecSegment<T>;

    Arena* a = nullptr;
    ArenaPtr<Segment> first = {};
    ArenaPtr<Segment> last = {};
    int len = 0;
#if defined(DEBUG)
    int dbgId = 0;
    int dbgTotalCap = 0;
    int dbgSegs = 0;

    ArenaVec(GPUI_VEC_DBG_ARGS0) noexcept GPUI_VEC_DBG_INIT('A') {}

    ~ArenaVec() { VecDbgArenaDeath(dbgId, len, dbgTotalCap, dbgSegs); }
#endif

    T& operator[](int idx) const {
        Segment* seg = ArenaPtrGet(a, first);
        if (first == last) {
            return seg->Els()[idx];
        }
        while (idx >= seg->base + seg->len) {
            seg = ArenaPtrGet(a, seg->next);
        }
        return seg->Els()[idx - seg->base];
    }

    struct Iter {
        Arena* a;
        Segment* seg;
        int idx;

        void Normalize() {
            while (seg && idx >= seg->len) {
                seg = ArenaPtrGet(a, seg->next);
                idx = 0;
            }
        }
        T& operator*() const { return seg->Els()[idx]; }
        T* operator->() const { return &seg->Els()[idx]; }
        Iter& operator++() {
            idx++;
            if (idx >= seg->len) {
                seg = ArenaPtrGet(a, seg->next);
                idx = 0;
                Normalize();
            }
            return *this;
        }
        bool operator!=(const Iter& o) const {
            return seg != o.seg || idx != o.idx;
        }
    };

    Iter begin() const {
        Iter it = {a, ArenaPtrGet(a, first), 0};
        it.Normalize();
        return it;
    }
    Iter end() const { return Iter{a, nullptr, 0}; }

    bool Append(Arena* arena, const T& el) { return AppendMany(arena, &el, 1); }

    bool AppendMany(Arena* arena, const T* src, int n) {
        while (n > 0) {
            Segment* seg = ArenaPtrGet(a, last);
            if (!seg || seg->len >= seg->cap) {
                seg = NextSegment(arena, n);
                if (!seg) {
                    return false;
                }
            }
            int room = seg->cap - seg->len;
            int take = n < room ? n : room;
            for (int i = 0; i < take; i++) {
                seg->Els()[seg->len + i] = src[i];
            }
            seg->len += take;
            len += take;
            src += take;
            n -= take;
        }
        return true;
    }

    bool Reserve(Arena* arena, int n) {
        Segment* seg = ArenaPtrGet(a, last);
        if (seg && seg->cap - seg->len >= n) {
            return true;
        }
        return NextSegment(arena, n) != nullptr;
    }

    void Truncate(int newLen) {
        if (newLen < 0) {
            newLen = 0;
        }
        if (newLen >= len) {
            return;
        }
        ArenaPtr<Segment> at = first;
        Segment* seg = ArenaPtrGet(a, at);
        while (seg && seg->base + seg->len <= newLen) {
            at = seg->next;
            seg = ArenaPtrGet(a, at);
        }
        if (seg) {
            seg->len = newLen - seg->base;
            last = at;
            for (Segment* s = ArenaPtrGet(a, seg->next); s;
                 s = ArenaPtrGet(a, s->next)) {
                s->len = 0;
            }
        }
        len = newLen;
    }

    void Pop() { Truncate(len - 1); }

    T* Flatten(Arena* into) const {
        if (len == 0) {
            return nullptr;
        }
        if (first == last) {
            return ArenaPtrGet(a, first)->Els();
        }
        T* out = (T*)ArenaVecAlloc(into, len, (int)sizeof(T), (int)alignof(T));
        if (!out) {
            return nullptr;
        }
        int at = 0;
        for (const T& el : *this) {
            out[at++] = el;
        }
        return out;
    }

    static constexpr int CapFor(int count, int bytes) {
        int byBytes = bytes / (int)sizeof(T);
        if (byBytes < 1) {
            byBytes = 1;
        }
        return byBytes < count ? byBytes : count;
    }

    static int NextCap(int prevCap) {
        const int steps[3] = {
            CapFor(kArenaVecCap0, kArenaVecBytes0),
            CapFor(kArenaVecCap1, kArenaVecBytes1),
            CapFor(kArenaVecCap2, kArenaVecBytes2),
        };
        for (int s : steps) {
            if (prevCap < s) {
                return s;
            }
        }
        return prevCap * 2;
    }

    GPUI_NOINLINE Segment* NextSegment(Arena* arena, int want) {
        a = arena;
#if defined(DEBUG)
        if (dbgId == 0) {
            dbgId = VecDbgBirth("<no-constructor>", 0, "", 'A', (int)sizeof(T));
        }
#endif
        Segment* lastSeg = ArenaPtrGet(a, last);
#if defined(DEBUG)
        int dbgPrevCap = lastSeg ? lastSeg->cap : 0;
#endif
        ArenaPtr<Segment> reuseAt =
            lastSeg ? lastSeg->next : ArenaPtr<Segment>{};
        Segment* reuse = ArenaPtrGet(a, reuseAt);
        if (reuse && reuse->cap >= want) {
            reuse->len = 0;
            reuse->base = len;
            last = reuseAt;
#if defined(DEBUG)
            VecDbgSegment(dbgId, len, want, dbgPrevCap, reuse->cap, dbgTotalCap,
                          true);
#endif
            return reuse;
        }
        int cap = NextCap(lastSeg ? lastSeg->cap : 0);
        if (cap < want) {
            cap = want;
        }
        int align = (int)alignof(T) > 8 ? (int)alignof(T) : 8;
        void* mem =
            ArenaVecAlloc(a, cap, (int)sizeof(T), align, Segment::HeaderSize());
        if (!mem) {
            return nullptr;
        }
        Segment* seg = (Segment*)mem;
        seg->next = {};
        seg->base = len;
        seg->len = 0;
        seg->cap = cap;
        ArenaPtr<Segment> at = ArenaPtrOf(a, seg);
        if (lastSeg) {
            lastSeg->next = at;
        } else {
            first = at;
        }
        last = at;
#if defined(DEBUG)
        dbgTotalCap += cap;
        dbgSegs++;
        VecDbgSegment(dbgId, len, want, dbgPrevCap, cap, dbgTotalCap, false);
#endif
        return seg;
    }
};

template <typename T>
inline int len(const ArenaVec<T>& v) {
    return v.len;
}
template <typename T>
inline int len(const ArenaVec<T>* v) {
    return v->len;
}

struct PointF {
    float x = 0.0f;
    float y = 0.0f;

    static constexpr PointF Zero() { return {0.0f, 0.0f}; }
};

constexpr bool operator==(PointF a, PointF b) {
    return a.x == b.x && a.y == b.y;
}

constexpr bool operator!=(PointF a, PointF b) {
    return !(a == b);
}

constexpr PointF operator+(PointF a, PointF b) {
    return {a.x + b.x, a.y + b.y};
}

struct SizeF {
    float w = 0.0f;
    float h = 0.0f;

    static constexpr SizeF Zero() { return {0.0f, 0.0f}; }
};

constexpr bool operator==(SizeF a, SizeF b) {
    return a.w == b.w && a.h == b.h;
}

constexpr bool operator!=(SizeF a, SizeF b) {
    return !(a == b);
}

constexpr SizeF operator+(SizeF a, SizeF b) {
    return {a.w + b.w, a.h + b.h};
}

constexpr SizeF operator-(SizeF a, SizeF b) {
    return {a.w - b.w, a.h - b.h};
}

struct RectF {
    float left = 0.0f;
    float right = 0.0f;
    float top = 0.0f;
    float bottom = 0.0f;

    static constexpr RectF Zero() { return {0.0f, 0.0f, 0.0f, 0.0f}; }
    static constexpr RectF New(float l, float r, float t, float b) {
        return {l, r, t, b};
    }

    constexpr float HorizontalAxisSum() const { return left + right; }
    constexpr float VerticalAxisSum() const { return top + bottom; }
    constexpr SizeF SumAxes() const { return {left + right, top + bottom}; }

    constexpr RectF Union(RectF other) const {
        return {left < other.left ? left : other.left,
                right > other.right ? right : other.right,
                top < other.top ? top : other.top,
                bottom > other.bottom ? bottom : other.bottom};
    }
};

constexpr bool operator==(RectF a, RectF b) {
    return a.left == b.left && a.right == b.right && a.top == b.top &&
           a.bottom == b.bottom;
}

constexpr bool operator!=(RectF a, RectF b) {
    return !(a == b);
}

constexpr RectF operator+(RectF a, RectF b) {
    return {a.left + b.left, a.right + b.right, a.top + b.top,
            a.bottom + b.bottom};
}

struct LocalDate {
    int year = 0;
    int month = 0;
    int day = 0;
};

LocalDate DateToday();
LocalDate DateAddDays(LocalDate base, int days);

struct LocalTime {
    int hour = 0;
    int minute = 0;
    int second = 0;
};

inline bool operator==(LocalTime a, LocalTime b) {
    return a.hour == b.hour && a.minute == b.minute && a.second == b.second;
}
inline bool operator!=(LocalTime a, LocalTime b) {
    return !(a == b);
}

LocalTime TimeOfDayNow();

void StrFree(Str s);
void StrFree(const char*) = delete;

void StrVecFree(Vec<Str>* v);

Str StrDup(Arena*, Str str);
Str StrDup(Str s);

void StrDup2(Str s1, Str s2, Str& s1Out, Str& s2Out);

GPUI_NOINLINE bool StrEqRest(Str s1, Str s2);
inline bool StrEq(Str s1, Str s2) {
    if (len(s1) != len(s2)) {
        return false;
    }
    return StrEqRest(s1, s2);
}
inline bool StrEq(Str s1, const char* s2) {
    return StrEq(s1, Str(s2));
}
int StrCmp(Str s1, Str s2);
GPUI_NOINLINE bool StrEqIRest(Str s1, Str s2);
inline bool StrEqI(Str s1, Str s2) {
    if (len(s1) != len(s2)) {
        return false;
    }
    return StrEqIRest(s1, s2);
}
inline bool StrEqI(Str s1, const char* s2) {
    return StrEqI(s1, Str(s2));
}
bool StrStartsWith(Str s, Str prefix);

inline bool ScanSkipQuoted(char c, char* quote) {
    if (*quote) {
        if (c == *quote) {
            *quote = 0;
        }
        return true;
    }
    if (c == '"' || c == '\'') {
        *quote = c;
        return true;
    }
    return false;
}
inline bool StrStartsWith(Str s, const char* prefix) {
    return StrStartsWith(s, Str(prefix));
}
bool StrStartsWithAny(Str s, const char* chars);
bool StrStartsWithI(Str s, Str prefix);
inline bool StrStartsWithI(Str s, const char* prefix) {
    return StrStartsWithI(s, Str(prefix));
}
bool StrEndsWith(Str s, Str suffix);
inline bool StrEndsWith(Str s, const char* suffix) {
    return StrEndsWith(s, Str(suffix));
}
bool StrEndsWithI(Str s, Str suffix);
inline bool StrEndsWithI(Str s, const char* suffix) {
    return StrEndsWithI(s, Str(suffix));
}
int StrFind(Str s, Str sub);
inline int StrFind(Str s, const char* sub) {
    return StrFind(s, Str(sub));
}
int StrFindI(Str s, Str sub);
inline int StrFindI(Str s, const char* sub) {
    return StrFindI(s, Str(sub));
}
inline bool StrContains(Str s, Str sub) {
    return StrFind(s, sub) >= 0;
}
inline bool StrContainsI(Str s, Str sub) {
    return StrFindI(s, sub) >= 0;
}
Str StrTrimAscii(Str s);

Str StrTrim(Str s);
Str StrReplaceAll(Str value, Str from, Str to);

using SeqStrings = const char*;

Str SeqStrFirst(SeqStrings strs);
Str SeqStrNext(Str s);
int SeqStrIndex(SeqStrings strs, Str toFind);
int SeqStrIndexIS(SeqStrings strs, Str toFind);
bool SeqStrContainsI(SeqStrings strs, Str toFind);
Str SeqStrByIndex(SeqStrings strs, int idx);
int SeqStrCount(SeqStrings strs);
void StrLowerAscii(char* s);

constexpr int HexDigitValue(char c) {
    return c >= '0' && c <= '9'   ? c - '0'
           : c >= 'a' && c <= 'f' ? c - 'a' + 10
           : c >= 'A' && c <= 'F' ? c - 'A' + 10
                                  : -1;
}

void HexEncode(const void* bytes, int n, char* out);

bool ParseHexRgba(Str digits, uint32_t* rgba);

int PercentDecode(Str s, char* out);

constexpr bool IsUnicodeWhitespace(uint32_t cp) {
    return (cp >= 0x09 && cp <= 0x0D) || cp == 0x20 || cp == 0x85 ||
           cp == 0xA0 || cp == 0x1680 || (cp >= 0x2000 && cp <= 0x200A) ||
           cp == 0x2028 || cp == 0x2029 || cp == 0x202F || cp == 0x205F ||
           cp == 0x3000;
}

int Utf8Encode(char* out, uint32_t cp);

constexpr int Utf8LeadLen(uint8_t lead) {
    return (lead & 0xE0) == 0xC0   ? 2
           : (lead & 0xF0) == 0xE0 ? 3
           : (lead & 0xF8) == 0xF0 ? 4
                                   : 1;
}

int Utf8At(Str s, int i, uint32_t* out);

int Utf8Prev(Str s, int i);

int Utf8StrictAt(const uint8_t* b, int avail, uint32_t* cp);

bool Utf8IsCharBoundary(Str s, int i);

int Utf8CharCount(Str s);

Str HtmlNamedCharRef(Str name);

int HtmlNamedCharRefCount();
void HtmlNamedCharRefAt(int i, Str* name, Str* value);

struct StrBuilder : Vec<char> {
    Arena* a = nullptr;

    explicit StrBuilder(Arena* arena = nullptr) : a(arena) {}

    void Reset(Str s = {});
    bool Reserve(int cap);
    bool AppendChar(char c);
    bool Append(Str src);

    bool AppendUtf8(uint32_t cp);
    char RemoveAt(int idx, int count = 1);
    char RemoveLast();
    Str TakeStr();
    char LastChar() const;
};

void AppendHtmlEscaped(StrBuilder& out, Str value, bool escapeGt,
                       bool escapeQuote);

void StrBuilderUseExternalBuffer(StrBuilder& b, Str buf);

struct FmtArg {
    enum class Kind : uint8_t {
        Char,
        Int,
        Ptr,
        Float,
        Double,
        Str,
        RawStr,
        Any,
        None,
    };

    Kind t{Kind::None};
    union {
        Str str;
        char c;
        int64_t i;
        float f;
        double d;
        const void* ptr;
    };

    FmtArg() : i{0} {}
    explicit FmtArg(char c_) : t{Kind::Char}, c{c_} {}
    explicit FmtArg(int arg) : t{Kind::Int}, i{(int64_t)arg} {}
    explicit FmtArg(unsigned int arg) : t{Kind::Int}, i{(int64_t)arg} {}
    explicit FmtArg(long arg) : t{Kind::Int}, i{(int64_t)arg} {}
    explicit FmtArg(unsigned long arg) : t{Kind::Int}, i{(int64_t)arg} {}
    explicit FmtArg(long long arg) : t{Kind::Int}, i{(int64_t)arg} {}
    explicit FmtArg(unsigned long long arg) : t{Kind::Int}, i{(int64_t)arg} {}
    explicit FmtArg(float f_) : t{Kind::Float}, f{f_} {}
    explicit FmtArg(double d_) : t{Kind::Double}, d{d_} {}
    explicit FmtArg(Str arg) : t{Kind::Str}, str{arg} {}
    explicit FmtArg(const void* p) : t{Kind::Ptr}, ptr{p} {}
    FmtArg(char*) = delete;
    FmtArg(const char*) = delete;
    FmtArg(wchar_t*) = delete;
    FmtArg(const wchar_t*) = delete;
};

TempStr FormatTempArgs(const char* fmt, const FmtArg** args, int nArgs);

inline TempStr FormatTemp(const char* fmt) {
    return FormatTempArgs(fmt, nullptr, 0);
}

template <typename... TArgs>
TempStr FormatTemp(const char* fmt, const TArgs&... args) {
    const FmtArg argv[] = {FmtArg(args)...};
    const FmtArg* argp[sizeof...(TArgs)];
    int n = (int)sizeof...(TArgs);
    for (int i = 0; i < n; i++) {
        argp[i] = &argv[i];
    }
    return FormatTempArgs(fmt, argp, n);
}

template <typename... TArgs>
inline TempStr fmt(const char* format, const TArgs&... args) {
    return FormatTemp(format, args...);
}

template <typename... TArgs>
inline void logf(const char* format, const TArgs&... args) {
    log(FormatTemp(format, args...));
}
}

#endif

#line 1 "src/wry/wry.h"

#if GPUI_OS_WASM
#define GPUI_WRY_UNSUPPORTED 1
#define GPUI_WRY_UNSUPPORTED_REASON "no webview backend on this platform"
#elif GPUI_OS_LINUX && !GPUI_HAVE_WEBKITGTK
#define GPUI_WRY_UNSUPPORTED 1
#define GPUI_WRY_UNSUPPORTED_REASON \
    "built without WebKitGTK, so there is no webview here"
#else
#define GPUI_WRY_UNSUPPORTED 0
#endif

namespace wry {

using base::Str;
using base::Vec;

struct Position {
    double x = 0;
    double y = 0;
    bool logical = true;
};

struct Size {
    double width = 0;
    double height = 0;
    bool logical = true;
};

struct Rect {
    Position position;
    Size size;
};

inline Position LogicalPosition(double x, double y) {
    return Position{x, y, true};
}
inline Position PhysicalPosition(double x, double y) {
    return Position{x, y, false};
}
inline Size LogicalSize(double w, double h) {
    return Size{w, h, true};
}
inline Size PhysicalSize(double w, double h) {
    return Size{w, h, false};
}

struct Rgba {
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;
    uint8_t a = 0;
};

enum class Theme : uint8_t {
    Dark,
    Light,
    Auto,
};

enum class PageLoadEvent : uint8_t {
    Started,
    Finished,
};

enum class ScrollBarStyle : uint8_t {
    Default,
    FluentOverlay,
};

enum class MemoryUsageLevel : uint8_t {
    Normal,
    Low,
};

enum class BackgroundThrottlingPolicy : uint8_t {
    Disabled,
    Suspend,
    Throttle,
};

enum class ProxyKind : uint8_t {
    None,
    Http,
    Socks5,
};

struct ProxyConfig {
    ProxyKind kind = ProxyKind::None;
    Str host;
    Str port;
};

struct InitializationScript {
    Str script;

    bool forMainFrameOnly = true;
};

struct Header {
    Str name;
    Str value;
};

struct Request {
    Str method;
    Str uri;
    const Header* headers = nullptr;
    int headerCount = 0;
    const uint8_t* body = nullptr;
    int bodyLen = 0;
};

struct Response {
    int status = 200;
    const Header* headers = nullptr;
    int headerCount = 0;
    const uint8_t* body = nullptr;
    int bodyLen = 0;
};

struct RequestResponder;
void Respond(RequestResponder* responder, const Response* response);

struct CustomProtocol {
    Str name;
    void* ctx = nullptr;
    void (*handler)(void* ctx, Str id, const Request* request,
                    RequestResponder* responder) = nullptr;
};

int CustomProtocolsAppendCopy(Vec<CustomProtocol>* protocols,
                              const CustomProtocol& protocol);
void CustomProtocolsFree(Vec<CustomProtocol>* protocols);

void CustomProtocolDispatch(const CustomProtocol& protocol, Str id,
                            const Request* request,
                            RequestResponder* responder);

struct WebView;

enum class NewWindowResponse : uint8_t {
    Allow,
    Create,
    Deny,
};

struct NewWindowFeatures {
    bool hasPosition = false;
    double x = 0;
    double y = 0;
    bool hasSize = false;
    double width = 0;
    double height = 0;
    WebView* opener = nullptr;

    void* targetConfiguration = nullptr;
};

using DownloadStartedHandler = bool (*)(void* ctx, Str url, Str* path);

using DownloadCompletedHandler = void (*)(void* ctx, Str url, const Str* path,
                                          bool success);

enum class DragDropKind : uint8_t {
    Enter,
    Over,
    Drop,
    Leave,
};

struct DragDropEvent {
    DragDropKind kind = DragDropKind::Leave;
    const Str* paths = nullptr;
    int pathCount = 0;
    int32_t x = 0;
    int32_t y = 0;
};

using DragDropHandler = bool (*)(void* ctx, const DragDropEvent* event);

enum class CookieSameSite : uint8_t {
    None,
    Lax,
    Strict,
};

struct Cookie {
    Str name;
    Str value;
    Str domain;
    Str path;
    bool hasHttpOnly = false;
    bool httpOnly = false;
    bool hasSecure = false;
    bool secure = false;
    bool hasSameSite = false;
    CookieSameSite sameSite = CookieSameSite::Lax;
    bool session = true;
    bool hasExpires = false;
    int64_t expiresUnixSeconds = 0;
    bool hasMaxAge = false;
    int64_t maxAgeSeconds = 0;
};

void CookieListFree(Vec<Cookie>* cookies);

bool MacCookieMatchesUrl(const Cookie* cookie, Str scheme, Str domain);
Str MacDownloadFileNameTemp(Str suggested, int collision);

enum class PermissionKind : uint8_t {
    Microphone,
    Camera,
    Geolocation,
    Notifications,
    ClipboardRead,
    DisplayCapture,
    Midi,
    Sensors,
    MediaKeySystemAccess,
    LocalFonts,
    WindowManagement,
    PointerLock,
    AutomaticDownloads,
    FileSystemAccess,
    Autoplay,
    Other,
};

enum class PermissionResponse : uint8_t {
    Default,
    Allow,
    Deny
};

struct WebViewHandlers {
    static bool AllowDownload(void*, Str, Str*) { return true; }

    void* ctx = nullptr;

    void (*ipcHandler)(void* ctx, Str url, Str body) = nullptr;

    bool (*navigationHandler)(void* ctx, Str url) = nullptr;
    void (*documentTitleChangedHandler)(void* ctx, Str title) = nullptr;
    void (*onPageLoadHandler)(void* ctx, PageLoadEvent event,
                              Str url) = nullptr;

    void (*processFailedHandler)(void* ctx, int kind) = nullptr;

    DownloadStartedHandler downloadStartedHandler = AllowDownload;
    DownloadCompletedHandler downloadCompletedHandler = nullptr;
    DragDropHandler dragDropHandler = nullptr;
    PermissionResponse (*permissionHandler)(void* ctx,
                                            PermissionKind kind) = nullptr;

    NewWindowResponse (*newWindowReqHandler)(
        void* ctx, Str url, const NewWindowFeatures* features,
        WebView** createdWebView) = nullptr;
};

PermissionResponse WebViewMediaPermission(const WebViewHandlers* handlers,
                                          bool audio, bool video);

inline void WebViewHandlersSet(WebViewHandlers* dst,
                               const WebViewHandlers* attrs) {
    *dst = *attrs;
}

struct WebViewAttributes : WebViewHandlers {

    Str id;

    Str dataDirectory;
    Str userAgent;
    bool visible = true;
    bool transparent = false;
    bool hasBackgroundColor = false;
    Rgba backgroundColor;

    Str url;

    const Header* headers = nullptr;
    int headerCount = 0;

    Str html;
    bool zoomHotkeysEnabled = false;
    bool generalAutofillEnabled = true;
    const InitializationScript* initializationScripts = nullptr;
    int initializationScriptCount = 0;
    const CustomProtocol* customProtocols = nullptr;
    int customProtocolCount = 0;

    bool clipboard = false;
#if defined(DEBUG) || defined(_DEBUG)
    bool devtools = true;
#else
    bool devtools = false;
#endif

    bool acceptFirstMouse = false;
    bool backForwardNavigationGestures = false;
    bool incognito = false;
    bool autoplay = true;
    ProxyConfig proxyConfig;
    bool focused = true;

    bool hasBounds = true;

    Rect bounds = {{0, 0, true}, {200, 200, true}};

    bool hasBackgroundThrottling = false;
    BackgroundThrottlingPolicy backgroundThrottling =
        BackgroundThrottlingPolicy::Disabled;
    bool javascriptDisabled = false;

    bool hasDataStoreIdentifier = false;
    uint8_t dataStoreIdentifier[16] = {};

    bool hasTrafficLightInset = false;
    Position trafficLightInset;

    bool allowLinkPreview = true;

    void* webviewConfiguration = nullptr;

    Str additionalBrowserArgs;
    bool browserAcceleratorKeys = true;
    bool defaultContextMenus = true;
    bool hasTheme = false;
    Theme theme = Theme::Auto;

    bool useHttpsScheme = false;
    ScrollBarStyle scrollBarStyle = ScrollBarStyle::Default;
    bool browserExtensionsEnabled = false;

    Str extensionPath;

    void* webviewEnvironment = nullptr;
};

WebView* WebViewNew(void* parentWindow, const WebViewAttributes* attrs,
                    bool asChild);

void WebViewFree(WebView* webview);

Str WebViewId(WebView* webview);

bool WebViewEval(WebView* webview, Str js);

bool WebViewEvalWithCallback(WebView* webview, Str js, void* ctx,
                             void (*callback)(void* ctx, Str result));

Str WebViewUrlTemp(WebView* webview);

bool WebViewLoadUrl(WebView* webview, Str url);

bool WebViewLoadUrlWithHeaders(WebView* webview, Str url, const Header* headers,
                               int headerCount);

bool WebViewLoadHtml(WebView* webview, Str html);

bool WebViewReload(WebView* webview);
bool WebViewGoBack(WebView* webview);
bool WebViewGoForward(WebView* webview);
bool WebViewCanGoBack(WebView* webview, bool* out);
bool WebViewCanGoForward(WebView* webview, bool* out);

bool WebViewBounds(WebView* webview, Rect* out);

bool WebViewSetBounds(WebView* webview, Rect bounds);
#if GPUI_OS_MAC || (GPUI_OS_LINUX && !GPUI_WRY_UNSUPPORTED)
#define GPUI_WRY_CLIPPED_CHILD 1

bool WebViewSetClippedBounds(WebView* webview, Rect document, Rect visible);

bool WebViewSetVisibleRegion(WebView* webview, const Rect* pieces, int count);
#else
#define GPUI_WRY_CLIPPED_CHILD 0
#endif
#if GPUI_OS_MAC || \
    (GPUI_WRY_CLIPPED_CHILD && defined(GPUI_HAVE_X11_NATIVE_OVERLAY))
#define GPUI_WRY_INPUT_REGION 1

bool WebViewSetInputRegion(WebView* webview, const Rect* pieces, int count);
#else
#define GPUI_WRY_INPUT_REGION 0
#endif
#if GPUI_OS_WINDOWS || GPUI_WRY_CLIPPED_CHILD
#define GPUI_WRY_SNAPSHOT 1

using WebViewSnapshotFn = void (*)(void*, const uint8_t*, int);
void WebViewSnapshot(WebView* webview, void* user, WebViewSnapshotFn complete);
#else
#define GPUI_WRY_SNAPSHOT 0
#endif

bool WebViewSetVisible(WebView* webview, bool visible);

bool WebViewFocus(WebView* webview);

bool WebViewFocusParent(WebView* webview);

bool WebViewZoom(WebView* webview, double scaleFactor);

bool WebViewSetUserZoom(WebView* webview, double zoom);

bool WebViewMatchPageScale(WebView* webview, float gpuiScale);

Str WebViewLastError();

void WebViewSetLastError(const char* message);

typedef void (*WebViewPageClick)(void* user, int button, float x, float y,
                                 float gdkScale);
void WebViewSetPageClick(WebView* webview, WebViewPageClick fn, void* user);

bool WebViewSetBackgroundColor(WebView* webview, Rgba color);

bool WebViewSetTheme(WebView* webview, Theme theme);

bool WebViewSetMemoryUsageLevel(WebView* webview, MemoryUsageLevel level);

bool WebViewReparent(WebView* webview, void* parentWindow);

#if GPUI_OS_LINUX

#if GPUI_WRY_UNSUPPORTED
inline void WebViewDetachX11Children(void*) {}
#else
void WebViewDetachX11Children(void* parentWindow);
#endif
#endif

bool WebViewSetTrafficLightInset(WebView* webview, Position position);

bool WebViewPrint(WebView* webview);

bool WebViewClearAllBrowsingData(WebView* webview);

bool WebViewCookies(WebView* webview, Vec<Cookie>* out);
bool WebViewCookiesForUrl(WebView* webview, Str url, Vec<Cookie>* out);
bool WebViewSetCookie(WebView* webview, const Cookie* cookie);
bool WebViewDeleteCookie(WebView* webview, const Cookie* cookie);

void WebViewOpenDevtools(WebView* webview);
void WebViewCloseDevtools(WebView* webview);
bool WebViewIsDevtoolsOpen(WebView* webview);

#if GPUI_OS_WINDOWS

void* WebViewControllerRaw(WebView* webview);
void* WebViewEnvironmentRaw(WebView* webview);
void* WebViewNativeRaw(WebView* webview);
#elif GPUI_OS_MAC

void* WebViewNativeRaw(WebView* webview);
#endif

Str WorkAroundUriPrefix(Str httpOrHttps, Str protocol);

bool IsWorkAroundUri(Str uri, Str httpOrHttps, Str protocol);

Str ApplyUriWorkAround(Str uri, Str httpOrHttps, Str protocol);
Str RevertUriWorkAround(Str uri, Str httpOrHttps, Str protocol);

Str ProxyUriTemp(const ProxyConfig* proxy);

Str PathFromFileUriTemp(Str uri);

void DownloadFileNameParts(Str uri, Str suggested, Str* stem, Str* ext);

double ScaleFactorFromScreen(int widthPx, int widthMm);

struct SyntheticMouseEvent {
    bool pressed = false;

    int button = 8;
    int x = 0;
    int y = 0;
    int buttons = 0;
    int detail = 1;
    bool ctrlKey = false;
    bool altKey = false;
    bool shiftKey = false;
    bool metaKey = false;
};
Str SyntheticMouseEventJsTemp(const SyntheticMouseEvent* ev);

struct PollFd {
    int fd;
    uint16_t events;
    uint16_t revents;
};

int EventLoopPrepare(PollFd** fds, int* timeoutMs);

void EventLoopDispatch();
#if GPUI_OS_WINDOWS || GPUI_OS_MAC || GPUI_WRY_UNSUPPORTED
inline int EventLoopPrepare(PollFd** fds, int* timeoutMs) {
    (void)timeoutMs;
    *fds = nullptr;
    return 0;
}
inline void EventLoopDispatch() {}
#endif

Str WebViewVersionTemp();

bool WebViewAvailable();

}

#endif
