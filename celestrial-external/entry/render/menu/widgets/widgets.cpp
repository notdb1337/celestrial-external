#include <entry/render/menu/widgets/widgets.h>

bool render::menu::widgets::color_picker( const char* label, ImVec4* color ) {
    bool changed = false;

    ImGui::PushID( label );
    ImGui::TextUnformatted( label );
    ImGui::SameLine( );

    if ( ImGui::ColorButton( encrypt( "##btn" ), *color, ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_AlphaPreview, ImVec2( 20, 20 ) ) )
        ImGui::OpenPopup( encrypt( "##popup" ) );

    if ( ImGui::BeginPopup( encrypt( "##popup" ) ) ) {
        changed = ImGui::ColorPicker4( encrypt( "##picker" ), ( float* ) color, ImGuiColorEditFlags_AlphaBar );
        ImGui::EndPopup( );
    }

    ImGui::PopID( );
    return changed;
}

bool render::menu::widgets::combo_box( const char* label, int* current_item, const char* const items[ ], int items_count ) {
    ImGui::PushID( label );
    bool changed = false;

    if ( ImGui::BeginCombo( encrypt( "##combo" ), items[ *current_item ] ) ) {
        for ( auto n = 0; n < items_count; n++ ) {
            bool is_selected = ( *current_item == n );
            if ( ImGui::Selectable( items[ n ], is_selected ) ) {
                *current_item = n;
                changed = true;
            }
            if ( is_selected )
                ImGui::SetItemDefaultFocus( );
        }
        ImGui::EndCombo( );
    }

    ImGui::PopID( );
    return changed;
}

bool render::menu::widgets::hotkey( const char* label, int& hotkey ) {
    ImGui::PushID( label );

    auto id = ImGui::GetID( label );
    static ImGuiID active_id = 0;
    static auto waiting = false;

    auto this_is_active = ( active_id == id );
    auto key_name = ( waiting && this_is_active )
        ? encrypt( "press a key..." )
        : ( hotkey == 0 ? encrypt( "none" ) : get_key_name( hotkey ) );

    if ( ImGui::Button( key_name.c_str( ) ) ) {
        waiting = true;
        active_id = id;
    }

    if ( waiting && this_is_active ) {
        for ( auto vk = 1; vk <= 254; ++vk ) {
            if ( GetAsyncKeyState( vk ) & 0x8000 ) {
                hotkey = vk;
                waiting = false;
                active_id = 0;
                break;
            }
        }
    }

    ImGui::PopID( );
    return false;
}