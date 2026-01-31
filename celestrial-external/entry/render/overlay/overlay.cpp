#include <entry/render/overlay/overlay.h>

HWND render::overlay::find_window( const char* class_name, const char* window_name ) {
    struct _context {
        const char* class_name;
        const char* window_name;
        HWND found_hwnd = nullptr;
        int match_count = 0;
    } context{ class_name, window_name };

    auto windows_callback = [ ] ( HWND hwnd, LPARAM lparam ) -> BOOL {
        auto ctx = reinterpret_cast< _context* >( lparam );

        char current_class[ 256 ] = {};
        char current_window[ 256 ] = {};

        if ( ctx->class_name && !GetClassNameA( hwnd, current_class, sizeof( current_class ) ) )
            return true;
        if ( ctx->window_name && !GetWindowTextA( hwnd, current_window, sizeof( current_window ) ) )
            return true;
        if ( ctx->class_name && strcmp( current_class, ctx->class_name ) != 0 )
            return true;
        if ( ctx->window_name && strcmp( current_window, ctx->window_name ) != 0 )
            return true;

        ctx->match_count++;
        if ( ctx->match_count == 1 ) {
            ctx->found_hwnd = hwnd;
            return false; 
        }

        return true;
        };

    EnumWindows( windows_callback, reinterpret_cast< LPARAM >( &context ) );
    return context.found_hwnd;
}

bool render::overlay::setup( ) {
    window_handle = find_window( encrypt( "Chrome_WidgetWin_1" ), encrypt( "CrosshairX" ) );
    if ( window_handle == nullptr )
        return false;

    SetLayeredWindowAttributes( window_handle, RGB( 0, 0, 0 ), BYTE( 255 ), LWA_ALPHA );

    MARGINS margins{ -1 };
    DwmExtendFrameIntoClientArea( window_handle, &margins );

    screen_size = ImVec2( ( float ) GetSystemMetrics( SM_CXSCREEN ), ( float ) GetSystemMetrics( SM_CYSCREEN ) );
    screen_center = ImVec2( screen_size.x / 2, screen_size.y / 2 );
    return true;
}
