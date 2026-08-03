// Auto-generated d3d9 forward thunks (jmp into real SysWOW64\d3d9.dll).
#pragma once
extern "C" void* p_D3DPERF_BeginEvent = 0;
extern "C" void* p_D3DPERF_EndEvent = 0;
extern "C" void* p_D3DPERF_GetStatus = 0;
extern "C" void* p_D3DPERF_QueryRepeatFrame = 0;
extern "C" void* p_D3DPERF_SetMarker = 0;
extern "C" void* p_D3DPERF_SetOptions = 0;
extern "C" void* p_D3DPERF_SetRegion = 0;
extern "C" void* p_DebugSetLevel = 0;
extern "C" void* p_DebugSetMute = 0;
extern "C" void* p_Direct3D9EnableMaximizedWindowedModeShim = 0;
extern "C" void* p_Direct3DCreate9On12 = 0;
extern "C" void* p_Direct3DCreate9On12Ex = 0;
extern "C" void* p_Direct3DShaderValidatorCreate9 = 0;
extern "C" void* p_PSGPError = 0;
extern "C" void* p_PSGPSampleTexture = 0;

extern "C" __declspec(naked) void t_D3DPERF_BeginEvent() { __asm { jmp dword ptr [p_D3DPERF_BeginEvent] } }
extern "C" __declspec(naked) void t_D3DPERF_EndEvent() { __asm { jmp dword ptr [p_D3DPERF_EndEvent] } }
extern "C" __declspec(naked) void t_D3DPERF_GetStatus() { __asm { jmp dword ptr [p_D3DPERF_GetStatus] } }
extern "C" __declspec(naked) void t_D3DPERF_QueryRepeatFrame() { __asm { jmp dword ptr [p_D3DPERF_QueryRepeatFrame] } }
extern "C" __declspec(naked) void t_D3DPERF_SetMarker() { __asm { jmp dword ptr [p_D3DPERF_SetMarker] } }
extern "C" __declspec(naked) void t_D3DPERF_SetOptions() { __asm { jmp dword ptr [p_D3DPERF_SetOptions] } }
extern "C" __declspec(naked) void t_D3DPERF_SetRegion() { __asm { jmp dword ptr [p_D3DPERF_SetRegion] } }
extern "C" __declspec(naked) void t_DebugSetLevel() { __asm { jmp dword ptr [p_DebugSetLevel] } }
extern "C" __declspec(naked) void t_DebugSetMute() { __asm { jmp dword ptr [p_DebugSetMute] } }
extern "C" __declspec(naked) void t_Direct3D9EnableMaximizedWindowedModeShim() { __asm { jmp dword ptr [p_Direct3D9EnableMaximizedWindowedModeShim] } }
extern "C" __declspec(naked) void t_Direct3DCreate9On12() { __asm { jmp dword ptr [p_Direct3DCreate9On12] } }
extern "C" __declspec(naked) void t_Direct3DCreate9On12Ex() { __asm { jmp dword ptr [p_Direct3DCreate9On12Ex] } }
extern "C" __declspec(naked) void t_Direct3DShaderValidatorCreate9() { __asm { jmp dword ptr [p_Direct3DShaderValidatorCreate9] } }
extern "C" __declspec(naked) void t_PSGPError() { __asm { jmp dword ptr [p_PSGPError] } }
extern "C" __declspec(naked) void t_PSGPSampleTexture() { __asm { jmp dword ptr [p_PSGPSampleTexture] } }

static void fillForwards(HMODULE h) {
    p_D3DPERF_BeginEvent = (void*)GetProcAddress(h, "D3DPERF_BeginEvent");
    p_D3DPERF_EndEvent = (void*)GetProcAddress(h, "D3DPERF_EndEvent");
    p_D3DPERF_GetStatus = (void*)GetProcAddress(h, "D3DPERF_GetStatus");
    p_D3DPERF_QueryRepeatFrame = (void*)GetProcAddress(h, "D3DPERF_QueryRepeatFrame");
    p_D3DPERF_SetMarker = (void*)GetProcAddress(h, "D3DPERF_SetMarker");
    p_D3DPERF_SetOptions = (void*)GetProcAddress(h, "D3DPERF_SetOptions");
    p_D3DPERF_SetRegion = (void*)GetProcAddress(h, "D3DPERF_SetRegion");
    p_DebugSetLevel = (void*)GetProcAddress(h, "DebugSetLevel");
    p_DebugSetMute = (void*)GetProcAddress(h, "DebugSetMute");
    p_Direct3D9EnableMaximizedWindowedModeShim = (void*)GetProcAddress(h, "Direct3D9EnableMaximizedWindowedModeShim");
    p_Direct3DCreate9On12 = (void*)GetProcAddress(h, "Direct3DCreate9On12");
    p_Direct3DCreate9On12Ex = (void*)GetProcAddress(h, "Direct3DCreate9On12Ex");
    p_Direct3DShaderValidatorCreate9 = (void*)GetProcAddress(h, "Direct3DShaderValidatorCreate9");
    p_PSGPError = (void*)GetProcAddress(h, "PSGPError");
    p_PSGPSampleTexture = (void*)GetProcAddress(h, "PSGPSampleTexture");
}
