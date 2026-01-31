#pragma once
#include <windows.h>
#include <sstream>

#include <entry/protection/encryption/oxorany_include.h>

namespace exception {
    long __stdcall exception_handler( EXCEPTION_POINTERS* exception_info ) {
        auto exception_code = exception_info->ExceptionRecord->ExceptionCode;
        auto exception_address = exception_info->ExceptionRecord->ExceptionAddress;
        auto exception_flags = exception_info->ExceptionRecord->ExceptionFlags;

        std::stringstream message;
        message << encrypt( "== exception caught ==\n" );
        message << encrypt( "exception_code: 0x" ) << std::hex << exception_code << "\n";
        message << encrypt( "exception_address: " ) << exception_address << "\n";
        message << encrypt( "exception_flags: " ) << std::dec << exception_flags << "\n";
        message << encrypt( "\n== register state ==\n" );
        message << encrypt( "rip: 0x" ) << std::hex << exception_info->ContextRecord->Rip << "\n";
        message << encrypt( "rsp: 0x" ) << exception_info->ContextRecord->Rsp << "\n";
        message << encrypt( "rax: 0x" ) << exception_info->ContextRecord->Rax << "\n";
        message << encrypt( "rbx: 0x" ) << exception_info->ContextRecord->Rbx << "\n";
        message << encrypt( "rcx: 0x" ) << exception_info->ContextRecord->Rcx << "\n";
        message << encrypt( "rdx: 0x" ) << exception_info->ContextRecord->Rdx << "\n";

        MessageBoxA( nullptr, message.str( ).c_str( ), encrypt( "exception handler" ), MB_ICONERROR );
        return EXCEPTION_EXECUTE_HANDLER;
    }
}