#ifndef _D3D8_H_
#define _D3D8_H_

#include <windows.h>
#include <objbase.h>

typedef enum _D3DFORMAT
{
    D3DFMT_UNKNOWN  = 0,
    D3DFMT_R8G8B8   = 20,
    D3DFMT_A8R8G8B8 = 21,
    D3DFMT_X8R8G8B8 = 22,
    D3DFMT_R5G6B5   = 23,
    D3DFMT_X1R5G5B5 = 24,
    D3DFMT_A1R5G5B5 = 25,
    D3DFMT_A4R4G4B4 = 26,
    D3DFMT_D16      = 80,
    D3DFMT_DXT1     = 0x31545844,
    D3DFMT_DXT3     = 0x33545844,
    D3DFMT_FORCE_DWORD = 0x7fffffff
} D3DFORMAT;

#define D3DDEVTYPE_HAL          1
#define D3DRTYPE_TEXTURE        3
#define D3DPOOL_DEFAULT         0
#define D3DPOOL_MANAGED         1
#define D3DUSAGE_RENDERTARGET   0x00000001L
#define D3DLOCK_NOOVERWRITE     0x00001000L
#define D3DLOCK_READONLY        0x00000010L
#define D3DLOCK_NOSYSLOCK       0x00000800L
#define D3DLOCK_NO_DIRTY_UPDATE 0x00008000L
#define D3DX_FILTER_POINT       2
#define D3DX_FILTER_LINEAR      3

typedef struct _D3DSURFACE_DESC
{
    D3DFORMAT Format;
    DWORD     Type;
    DWORD     Usage;
    DWORD     Pool;
    UINT      Size;
    DWORD     MultiSampleType;
    UINT      Width;
    UINT      Height;
} D3DSURFACE_DESC;

typedef struct _D3DLOCKED_RECT
{
    INT   Pitch;
    void *pBits;
} D3DLOCKED_RECT;

typedef DWORD D3DCOLOR;

typedef struct _D3DRECT
{
    LONG x1;
    LONG y1;
    LONG x2;
    LONG y2;
} D3DRECT;

typedef struct _D3DVIEWPORT8
{
    DWORD X;
    DWORD Y;
    DWORD Width;
    DWORD Height;
    float MinZ;
    float MaxZ;
} D3DVIEWPORT8;

typedef struct _D3DDISPLAYMODE
{
    UINT      Width;
    UINT      Height;
    UINT      RefreshRate;
    D3DFORMAT Format;
} D3DDISPLAYMODE;

#define D3DBACKBUFFER_TYPE_MONO 0
#define D3DTS_WORLD             256
#define D3DPT_TRIANGLELIST      4
#define D3DPT_TRIANGLESTRIP     5
#define D3DCLEAR_TARGET         0x00000001L
#define D3DCLEAR_ZBUFFER        0x00000002L
#define D3DCLEAR_STENCIL        0x00000004L
#define D3DTSS_MIPFILTER        18
#define D3DTEXF_NONE            0
#define D3DTEXF_POINT           1
#define D3DTEXF_LINEAR          2

typedef struct IDirect3DVertexBuffer8 IDirect3DVertexBuffer8;
typedef struct IDirect3DIndexBuffer8  IDirect3DIndexBuffer8;
typedef struct IDirect3D8        IDirect3D8;
typedef struct IDirect3DDevice8  IDirect3DDevice8;
typedef struct IDirect3DSurface8 IDirect3DSurface8;
typedef struct IDirect3DTexture8 IDirect3DTexture8;

#define D3D_SLOT(n) void *p_vSlot##n
#define D3D_METHOD(ret, name) ret (STDMETHODCALLTYPE *name)

typedef struct _D3DCAPS8
{
    DWORD DeviceType;
    UINT  AdapterOrdinal;
    DWORD Caps, Caps2, Caps3, PresentationIntervals;
    DWORD CursorCaps, DevCaps, PrimitiveMiscCaps, RasterCaps, ZCmpCaps, SrcBlendCaps, DestBlendCaps, AlphaCmpCaps;
    DWORD ShadeCaps, TextureCaps, TextureFilterCaps, CubeTextureFilterCaps, VolumeTextureFilterCaps;
    DWORD TextureAddressCaps, VolumeTextureAddressCaps, LineCaps;
    DWORD MaxTextureWidth, MaxTextureHeight, MaxVolumeExtent, MaxTextureRepeat, MaxTextureAspectRatio, MaxAnisotropy;
    float MaxVertexW, GuardBandLeft, GuardBandTop, GuardBandRight, GuardBandBottom, ExtentsAdjust;
    DWORD StencilCaps, FVFCaps, TextureOpCaps, MaxTextureBlendStages, MaxSimultaneousTextures;
    DWORD VertexProcessingCaps, MaxActiveLights, MaxUserClipPlanes, MaxVertexBlendMatrices, MaxVertexBlendMatrixIndex;
    float MaxPointSize;
    DWORD MaxPrimitiveCount, MaxVertexIndex, MaxStreams, MaxStreamStride, VertexShaderVersion, MaxVertexShaderConst;
    DWORD PixelShaderVersion;
    float MaxPixelShaderValue;
} D3DCAPS8;

typedef struct _D3DPRESENT_PARAMETERS_
{
    UINT      BackBufferWidth;
    UINT      BackBufferHeight;
    D3DFORMAT BackBufferFormat;
    UINT      BackBufferCount;
    DWORD     MultiSampleType;
    DWORD     SwapEffect;
    HWND      hDeviceWindow;
    BOOL      Windowed;
    BOOL      EnableAutoDepthStencil;
    D3DFORMAT AutoDepthStencilFormat;
    DWORD     Flags;
    UINT      FullScreen_RefreshRateInHz;
    UINT      FullScreen_PresentationInterval;
} D3DPRESENT_PARAMETERS;

struct IDirect3D8Vtbl
{
    D3D_SLOT(0); D3D_SLOT(1);
    D3D_METHOD(ULONG, Release)(IDirect3D8 *);
    D3D_SLOT(3); D3D_SLOT(4); D3D_SLOT(5); D3D_SLOT(6); D3D_SLOT(7);
    D3D_METHOD(HRESULT, GetAdapterDisplayMode)(IDirect3D8 *, UINT, D3DDISPLAYMODE *);
    D3D_SLOT(9);
    D3D_METHOD(HRESULT, CheckDeviceFormat)(IDirect3D8 *, UINT, DWORD, D3DFORMAT, DWORD, DWORD, D3DFORMAT);
    D3D_SLOT(11); D3D_SLOT(12);
    D3D_METHOD(HRESULT, GetDeviceCaps)(IDirect3D8 *, UINT, DWORD, D3DCAPS8 *);
    D3D_SLOT(14);
    D3D_METHOD(HRESULT, CreateDevice)(IDirect3D8 *, UINT, DWORD, HWND, DWORD, D3DPRESENT_PARAMETERS *, IDirect3DDevice8 **);
};
struct IDirect3D8 { struct IDirect3D8Vtbl *lpVtbl; };
IDirect3D8 *WINAPI Direct3DCreate8(UINT SDKVersion);

typedef struct _D3DCOLORVALUE { float r, g, b, a; } D3DCOLORVALUE;
typedef struct _D3DVECTOR { float x, y, z; } D3DVECTOR;
typedef struct _D3DMATERIAL8
{
    D3DCOLORVALUE Diffuse, Ambient, Specular, Emissive;
    float Power;
} D3DMATERIAL8;
typedef struct _D3DLIGHT8
{
    DWORD Type;
    D3DCOLORVALUE Diffuse, Specular, Ambient;
    D3DVECTOR Position, Direction;
    float Range, Falloff, Attenuation0, Attenuation1, Attenuation2, Theta, Phi;
} D3DLIGHT8;

struct IDirect3DDevice8Vtbl
{
    D3D_SLOT(0); D3D_SLOT(1);
    D3D_METHOD(ULONG, Release)(IDirect3DDevice8 *);
    D3D_SLOT(3); D3D_SLOT(4); D3D_SLOT(5); D3D_SLOT(6); D3D_SLOT(7);
    D3D_METHOD(HRESULT, GetDisplayMode)(IDirect3DDevice8 *, D3DDISPLAYMODE *);
    D3D_SLOT(9);
    D3D_SLOT(10); D3D_SLOT(11); D3D_SLOT(12); D3D_SLOT(13); D3D_SLOT(14);
    D3D_METHOD(HRESULT, Present)(IDirect3DDevice8 *, const RECT *, const RECT *, HWND, const RGNDATA *);
    D3D_METHOD(HRESULT, GetBackBuffer)(IDirect3DDevice8 *, UINT, DWORD, IDirect3DSurface8 **);
    D3D_SLOT(17); D3D_SLOT(18); D3D_SLOT(19);
    D3D_METHOD(HRESULT, CreateTexture)(IDirect3DDevice8 *, UINT, UINT, UINT, DWORD, D3DFORMAT, DWORD, IDirect3DTexture8 **);
    D3D_SLOT(21); D3D_SLOT(22);
    D3D_METHOD(HRESULT, CreateVertexBuffer)(IDirect3DDevice8 *, UINT, DWORD, DWORD, DWORD, IDirect3DVertexBuffer8 **);
    D3D_METHOD(HRESULT, CreateIndexBuffer)(IDirect3DDevice8 *, UINT, DWORD, D3DFORMAT, DWORD, IDirect3DIndexBuffer8 **);
    D3D_SLOT(25);
    D3D_METHOD(HRESULT, CreateDepthStencilSurface)(IDirect3DDevice8 *, UINT, UINT, D3DFORMAT, DWORD, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, CreateImageSurface)(IDirect3DDevice8 *, UINT, UINT, D3DFORMAT, IDirect3DSurface8 **);
    D3D_SLOT(28); D3D_SLOT(29);
    D3D_METHOD(HRESULT, GetFrontBuffer)(IDirect3DDevice8 *, IDirect3DSurface8 *);
    D3D_METHOD(HRESULT, SetRenderTarget)(IDirect3DDevice8 *, IDirect3DSurface8 *, IDirect3DSurface8 *);
    D3D_SLOT(32);
    D3D_METHOD(HRESULT, GetDepthStencilSurface)(IDirect3DDevice8 *, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, BeginScene)(IDirect3DDevice8 *);
    D3D_METHOD(HRESULT, EndScene)(IDirect3DDevice8 *);
    D3D_METHOD(HRESULT, Clear)(IDirect3DDevice8 *, DWORD, const D3DRECT *, DWORD, D3DCOLOR, float, DWORD);
    D3D_METHOD(HRESULT, SetTransform)(IDirect3DDevice8 *, DWORD, const void *);
    D3D_SLOT(38); D3D_SLOT(39);
    D3D_METHOD(HRESULT, SetViewport)(IDirect3DDevice8 *, const D3DVIEWPORT8 *);
    D3D_SLOT(41);
    D3D_METHOD(HRESULT, SetMaterial)(IDirect3DDevice8 *, const D3DMATERIAL8 *);
    D3D_SLOT(43);
    D3D_METHOD(HRESULT, SetLight)(IDirect3DDevice8 *, DWORD, const D3DLIGHT8 *);
    D3D_SLOT(45);
    D3D_METHOD(HRESULT, LightEnable)(IDirect3DDevice8 *, DWORD, BOOL);
    D3D_SLOT(47); D3D_SLOT(48); D3D_SLOT(49);
    D3D_METHOD(HRESULT, SetRenderState)(IDirect3DDevice8 *, DWORD, DWORD);
    D3D_SLOT(51); D3D_SLOT(52); D3D_SLOT(53); D3D_SLOT(54); D3D_SLOT(55); D3D_SLOT(56); D3D_SLOT(57); D3D_SLOT(58); D3D_SLOT(59); D3D_SLOT(60);
    D3D_METHOD(HRESULT, SetTexture)(IDirect3DDevice8 *, DWORD, IDirect3DTexture8 *);
    D3D_SLOT(62);
    D3D_METHOD(HRESULT, SetTextureStageState)(IDirect3DDevice8 *, DWORD, DWORD, DWORD);
    D3D_SLOT(64); D3D_SLOT(65); D3D_SLOT(66); D3D_SLOT(67); D3D_SLOT(68); D3D_SLOT(69);
    D3D_METHOD(HRESULT, DrawPrimitive)(IDirect3DDevice8 *, DWORD, UINT, UINT);
    D3D_METHOD(HRESULT, DrawIndexedPrimitive)(IDirect3DDevice8 *, DWORD, UINT, UINT, UINT, UINT);
    D3D_SLOT(72); D3D_SLOT(73); D3D_SLOT(74);
    D3D_METHOD(HRESULT, CreateVertexShader)(IDirect3DDevice8 *, const DWORD *, const DWORD *, DWORD *, DWORD);
    D3D_METHOD(HRESULT, SetVertexShader)(IDirect3DDevice8 *, DWORD);
    D3D_SLOT(77);
    D3D_METHOD(HRESULT, DeleteVertexShader)(IDirect3DDevice8 *, DWORD);
    D3D_SLOT(79); D3D_SLOT(80); D3D_SLOT(81); D3D_SLOT(82);
    D3D_METHOD(HRESULT, SetStreamSource)(IDirect3DDevice8 *, UINT, IDirect3DVertexBuffer8 *, UINT);
    D3D_SLOT(84);
    D3D_METHOD(HRESULT, SetIndices)(IDirect3DDevice8 *, IDirect3DIndexBuffer8 *, UINT);
};
struct IDirect3DDevice8 { struct IDirect3DDevice8Vtbl *lpVtbl; };

struct IDirect3DSurface8Vtbl
{
    D3D_SLOT(0); D3D_SLOT(1);
    D3D_METHOD(ULONG, Release)(IDirect3DSurface8 *);
    D3D_SLOT(3); D3D_SLOT(4); D3D_SLOT(5); D3D_SLOT(6); D3D_SLOT(7);
    D3D_METHOD(HRESULT, GetDesc)(IDirect3DSurface8 *, D3DSURFACE_DESC *);
    D3D_METHOD(HRESULT, LockRect)(IDirect3DSurface8 *, D3DLOCKED_RECT *, const RECT *, DWORD);
    D3D_METHOD(HRESULT, UnlockRect)(IDirect3DSurface8 *);
};
struct IDirect3DSurface8 { struct IDirect3DSurface8Vtbl *lpVtbl; };

struct IDirect3DTexture8Vtbl
{
    D3D_SLOT(0); D3D_SLOT(1);
    D3D_METHOD(ULONG, Release)(IDirect3DTexture8 *);
    D3D_SLOT(3); D3D_SLOT(4); D3D_SLOT(5); D3D_SLOT(6); D3D_SLOT(7); D3D_SLOT(8); D3D_SLOT(9);
    D3D_SLOT(10); D3D_SLOT(11); D3D_SLOT(12); D3D_SLOT(13);
    D3D_METHOD(HRESULT, GetLevelDesc)(IDirect3DTexture8 *, UINT, D3DSURFACE_DESC *);
    D3D_METHOD(HRESULT, GetSurfaceLevel)(IDirect3DTexture8 *, UINT, IDirect3DSurface8 **);
    D3D_METHOD(HRESULT, LockRect)(IDirect3DTexture8 *, UINT, D3DLOCKED_RECT *, const RECT *, DWORD);
    D3D_METHOD(HRESULT, UnlockRect)(IDirect3DTexture8 *, UINT);
};
struct IDirect3DTexture8 { struct IDirect3DTexture8Vtbl *lpVtbl; };

typedef struct _D3DVERTEXBUFFER_DESC
{
    D3DFORMAT Format;
    DWORD     Type;
    DWORD     Usage;
    DWORD     Pool;
    UINT      Size;
    DWORD     FVF;
} D3DVERTEXBUFFER_DESC;

typedef struct _D3DINDEXBUFFER_DESC
{
    D3DFORMAT Format;
    DWORD     Type;
    DWORD     Usage;
    DWORD     Pool;
    UINT      Size;
} D3DINDEXBUFFER_DESC;

struct IDirect3DVertexBuffer8Vtbl
{
    D3D_SLOT(0); D3D_SLOT(1);
    D3D_METHOD(ULONG, Release)(IDirect3DVertexBuffer8 *);
    D3D_SLOT(3); D3D_SLOT(4); D3D_SLOT(5); D3D_SLOT(6); D3D_SLOT(7); D3D_SLOT(8); D3D_SLOT(9); D3D_SLOT(10);
    D3D_METHOD(HRESULT, Lock)(IDirect3DVertexBuffer8 *, UINT, UINT, BYTE **, DWORD);
    D3D_METHOD(HRESULT, Unlock)(IDirect3DVertexBuffer8 *);
    D3D_METHOD(HRESULT, GetDesc)(IDirect3DVertexBuffer8 *, D3DVERTEXBUFFER_DESC *);
};
struct IDirect3DVertexBuffer8 { struct IDirect3DVertexBuffer8Vtbl *lpVtbl; };

struct IDirect3DIndexBuffer8Vtbl
{
    D3D_SLOT(0); D3D_SLOT(1);
    D3D_METHOD(ULONG, Release)(IDirect3DIndexBuffer8 *);
    D3D_SLOT(3); D3D_SLOT(4); D3D_SLOT(5); D3D_SLOT(6); D3D_SLOT(7); D3D_SLOT(8); D3D_SLOT(9); D3D_SLOT(10);
    D3D_METHOD(HRESULT, Lock)(IDirect3DIndexBuffer8 *, UINT, UINT, BYTE **, DWORD);
    D3D_METHOD(HRESULT, Unlock)(IDirect3DIndexBuffer8 *);
};
struct IDirect3DIndexBuffer8 { struct IDirect3DIndexBuffer8Vtbl *lpVtbl; };

#undef D3D_SLOT
#undef D3D_METHOD

HRESULT WINAPI D3DXCreateTexture(IDirect3DDevice8 *, UINT, UINT, UINT, DWORD, D3DFORMAT, DWORD, IDirect3DTexture8 **);
HRESULT WINAPI D3DXLoadSurfaceFromSurface(IDirect3DSurface8 *, const PALETTEENTRY *, const RECT *, IDirect3DSurface8 *,
                                          const PALETTEENTRY *, const RECT *, DWORD, DWORD);
HRESULT WINAPI D3DXLoadSurfaceFromMemory(IDirect3DSurface8 *, const PALETTEENTRY *, const RECT *, const void *,
                                         D3DFORMAT, UINT, const PALETTEENTRY *, const RECT *, DWORD, D3DCOLOR);
HRESULT WINAPI D3DXGetErrorStringA(HRESULT, LPSTR, UINT);

#endif
