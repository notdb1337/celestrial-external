#pragma once
#include <imgui.h>

#include <entry/protection/encryption/oxorany_include.h>
#include <entry/render/render.h>

namespace render::menu::widgets {
	bool color_picker( const char* label, ImVec4* color );
	bool combo_box( const char* label, int* current_item, const char* const items[ ], int items_count );

    inline std::string get_key_name( int vk ) {
        switch ( vk ) {
        case VK_LBUTTON: return encrypt( "mouse_left" );
        case VK_RBUTTON: return encrypt( "mouse_right" );
        case VK_MBUTTON: return encrypt( "mouse_middle" );
        case VK_XBUTTON1: return encrypt( "mouse_x1" );
        case VK_XBUTTON2: return encrypt( "mouse_x2" );

        case VK_SHIFT:
        case VK_LSHIFT: return encrypt( "left_shift" );
        case VK_RSHIFT: return encrypt( "right_shift" );
        case VK_CONTROL:
        case VK_LCONTROL: return encrypt( "left_control" );
        case VK_RCONTROL: return encrypt( "right_control" );
        case VK_MENU:
        case VK_LMENU: return encrypt( "left_alt" );
        case VK_RMENU: return encrypt( "right_alt" );

        case VK_RETURN: return encrypt( "enter" );
        case VK_SPACE:  return encrypt( "space" );
        case VK_TAB:    return encrypt( "tab" );
        case VK_BACK:   return encrypt( "backspace" );
        case VK_ESCAPE: return encrypt( "escape" );

        case VK_LEFT:   return encrypt( "arrow_left" );
        case VK_RIGHT:  return encrypt( "arrow_right" );
        case VK_UP:     return encrypt( "arrow_up" );
        case VK_DOWN:   return encrypt( "arrow_down" );

        default:
            if ( vk >= encrypt( 'A' ) && vk <= encrypt( 'Z' ) ) {
                std::string key( 1, static_cast< char >( vk ) );
                std::transform( key.begin( ), key.end( ), key.begin( ), ::tolower );
                return key.c_str( );
            }
            if ( vk >= encrypt( '0' ) && vk <= encrypt( '9' ) ) {
                std::string key( 1, static_cast< char >( vk ) );
                return key.c_str( );
            }

            return encrypt( "unknown" );
        }
    }

	bool hotkey( const char* label, int& hotkey );

    struct info_box {
        float y_offset = 30.f;
        float right_padding = 10.0f;
        float label_spacing = 14.f;
        float title_bar_height = 25.0f;
        float full_width = 0.0f;
        ImVec2 start_pos;
        int line_count;

        void begin( const char* title, ImVec2 position, float width, bool* moveable = nullptr ) {
            y_offset = 30.f;
            full_width = width;

            auto height = title_bar_height + ( line_count * label_spacing ) + 10.f;

            ImGui::PushStyleColor( ImGuiCol_WindowBg, ImVec4( 0.118f, 0.118f, 0.118f, 1.0f ) );
            ImGui::SetNextWindowPos( position, ImGuiCond_Once );
            ImGui::SetNextWindowSize( ImVec2( width, height ), ImGuiCond_Once );

            auto movable = moveable && *moveable ? ImGuiWindowFlags_None : ImGuiWindowFlags_NoMove;
            ImGui::Begin( title, 0,
                ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                movable | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse );

            auto draw_list = ImGui::GetWindowDrawList( );
            start_pos = ImGui::GetWindowPos( );

            draw_list->AddRectFilled( ImVec2( start_pos.x, start_pos.y ),
                ImVec2( start_pos.x + width, start_pos.y + title_bar_height ),
                ImColor( 20, 20, 20, 255 ), 2.3f );
            draw_list->AddLine( ImVec2( start_pos.x, start_pos.y + title_bar_height ),
                ImVec2( start_pos.x + width, start_pos.y + title_bar_height ),
                ImColor( 16, 16, 16, 255 ), 2.3f );

            auto text_size = ImGui::CalcTextSize( title );
            draw_list->AddText( ImVec2( start_pos.x + width / 2 - text_size.x / 2,
                start_pos.y + title_bar_height / 2 - text_size.y / 2 ),
                ImColor( 255, 255, 255, 255 ), title );
        }

        void text( const char* label, const std::string& value ) {
            auto label_position = ImVec2( 10.f, y_offset );
            auto value_size = ImGui::CalcTextSize( value.c_str( ) );
            auto value_position = ImVec2( full_width - value_size.x - right_padding, y_offset );

            ImGui::SetCursorPos( label_position );
            ImGui::Text( label );

            ImGui::SetCursorPos( value_position );
            ImGui::TextColored( ImVec4( 1.f, 1.f, 1.f, 0.5f ), encrypt( "%s" ), value.c_str( ) );

            y_offset += label_spacing;
        }

        void end( ) {
            ImGui::End( );
            ImGui::PopStyleColor( );
        }
    };
}