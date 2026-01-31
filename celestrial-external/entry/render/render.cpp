#include <entry/render/render.h>

void render::draw_text_outlined( ImVec2 pos, ImColor outline_color, const char* text, float outline_thickness ) {
    for ( auto dx = -outline_thickness; dx <= outline_thickness; dx++ ) {
        for ( auto dy = -outline_thickness; dy <= outline_thickness; dy++ ) {
            if ( dx == 0 && dy == 0 ) 
                continue;
            draw_list->AddText( ImVec2( pos.x + dx, pos.y + dy ), outline_color, text );
        }
    }
}

bool render::setup( ) {
    DXGI_SWAP_CHAIN_DESC swap_chain_description = {};
    swap_chain_description.BufferDesc.RefreshRate.Numerator = 60;
    swap_chain_description.BufferDesc.RefreshRate.Denominator = 1;
    swap_chain_description.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swap_chain_description.SampleDesc.Count = 1;
    swap_chain_description.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swap_chain_description.BufferCount = 2;
    swap_chain_description.OutputWindow = window_handle;
    swap_chain_description.Windowed = true;
    swap_chain_description.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    swap_chain_description.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    D3D_FEATURE_LEVEL feature_level;
    const D3D_FEATURE_LEVEL feature_levels[ 2 ] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };

    if ( FAILED( D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, feature_levels,
        2, D3D11_SDK_VERSION, &swap_chain_description,
        &swap_chain, &device, &feature_level, &device_context ) ) ) {
        return false;
    }

    ID3D11Texture2D* back_buffer = nullptr;
    swap_chain->GetBuffer( 0, IID_PPV_ARGS( &back_buffer ) );
    if ( !back_buffer )
        return false;

    device->CreateRenderTargetView( back_buffer, nullptr, &render_target );
    back_buffer->Release( );

    D3D11_BLEND_DESC blend_description = {};
    blend_description.RenderTarget[ 0 ].BlendEnable = true;
    blend_description.RenderTarget[ 0 ].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    blend_description.RenderTarget[ 0 ].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    blend_description.RenderTarget[ 0 ].BlendOp = D3D11_BLEND_OP_ADD;
    blend_description.RenderTarget[ 0 ].SrcBlendAlpha = D3D11_BLEND_ONE;
    blend_description.RenderTarget[ 0 ].DestBlendAlpha = D3D11_BLEND_ZERO;
    blend_description.RenderTarget[ 0 ].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blend_description.RenderTarget[ 0 ].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    
    ID3D11BlendState* blend_state = nullptr;
    device->CreateBlendState( &blend_description, &blend_state );
    device_context->OMSetBlendState( blend_state, nullptr, 0xffffffff );

    ShowWindow( window_handle, SW_SHOW );
    UpdateWindow( window_handle );

    ImGui::CreateContext( );
    ImGui::StyleColorsDark( );

    ImGui_ImplWin32_Init( window_handle );
    ImGui_ImplDX11_Init( device, device_context );

    ImGuiStyle& style = ImGui::GetStyle( );
    style.Alpha = 1;

    MSG message = {};
    while ( message.message != WM_QUIT ) {
        if ( PeekMessageA( &message, window_handle, 0, 0, PM_REMOVE ) ) {
            TranslateMessage( &message );
            DispatchMessageA( &message );
        }

        ImGui_ImplDX11_NewFrame( );
        ImGui_ImplWin32_NewFrame( );
        ImGui::NewFrame( );

        ImGuiIO& io = ImGui::GetIO( );

        draw_list = ImGui::GetBackgroundDrawList( );
        world::current_world = world::cached_world.read( );

        actors::player_actors = actors::cached_player_actors.read( );
        actors::pickup_actors = actors::cached_pickup_actors.read( );

        camera::update( );
        visuals::render( );
        pickups::render( );
        aimbot::render( );

        if ( GetAsyncKeyState( VK_INSERT ) & 1 )
            menu::draw_menu = !menu::draw_menu;

        if ( menu::draw_menu ) {
            POINT mouse;
            GetCursorPos( &mouse );
            ScreenToClient( window_handle, &mouse );
            io.MousePos = ImVec2( ( float )mouse.x, ( float )mouse.y );

            io.MouseDown[ 0 ] = ( GetAsyncKeyState( VK_LBUTTON ) & 0x8000 ) != 0;
            io.MouseDown[ 1 ] = ( GetAsyncKeyState( VK_RBUTTON ) & 0x8000 ) != 0;
            io.MouseDown[ 2 ] = ( GetAsyncKeyState( VK_MBUTTON ) & 0x8000 ) != 0;

            menu::render( );
        }

        menu::widgets::info_box watermark;
        watermark.line_count = 3;

        watermark.begin( encrypt( "watermark" ), ImVec2( 10, 10 ), 250, &menu::draw_menu );

        watermark.text( encrypt( "frames" ), std::to_string( ( int )io.Framerate ).c_str( ) );
        watermark.text( encrypt( "players_rendered" ), std::to_string( ( int )actors::player_actors.size( ) ).c_str( ) );
        watermark.text( encrypt( "pickups_rendered" ), std::to_string( ( int )actors::pickup_actors.size( ) ).c_str( ) );

        watermark.end( );

        ImGui::EndFrame( );
        ImGui::Render( );

        const float clear_color[ 4 ] = { 0.f, 0.f, 0.f, 0.f };
        device_context->OMSetRenderTargets( 1, &render_target, nullptr );
        device_context->ClearRenderTargetView( render_target, clear_color );
        ImGui_ImplDX11_RenderDrawData( ImGui::GetDrawData( ) );
        swap_chain->Present( 0, 0 );
    }

    ImGui_ImplDX11_Shutdown( );
    ImGui_ImplWin32_Shutdown( );
    ImGui::DestroyContext( );

    if ( render_target )
        render_target->Release( );

    if ( swap_chain )
        swap_chain->Release( );

    if ( device_context )
        device_context->Release( );

    if ( device )
        device->Release( );

    if ( blend_state )
        blend_state->Release( );

    return true;
}