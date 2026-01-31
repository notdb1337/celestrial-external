#include <entry/render/menu/menu.h>

void render::menu::render( ) {
    try {
        ImGui::Begin( encrypt( "celestrial-external" ), &draw_menu );
        if ( ImGui::BeginTabBar( encrypt( "tabs" ) ) ) {
            if ( ImGui::BeginTabItem( encrypt( "aimbot" ) ) ) {
                ImGui::Checkbox( encrypt( "enable" ), &strings::aimbot::enable );
                if ( strings::aimbot::enable ) {
                    ImGui::SameLine( );
                    widgets::hotkey( encrypt( "aimbot_hotkey" ), strings::aimbot::aimbot_hotkey );

                    ImGui::Checkbox( encrypt( "bezier_curve" ), &strings::aimbot::bezier_curve );
                    if ( strings::aimbot::bezier_curve ) {
                        ImGui::SliderInt( encrypt( "curve_points" ), &strings::aimbot::curve_points, 3, 10 );
                        ImGui::SliderFloat( encrypt( "curve_strength" ), &strings::aimbot::curve_strength, 0.f, 0.5f );
                    }

                    ImGui::Checkbox( encrypt( "prediction" ), &strings::aimbot::prediction );
                    ImGui::Checkbox( encrypt( "show_fov" ), &strings::aimbot::show_fov );
                    if ( strings::aimbot::show_fov )
                        ImGui::Checkbox( encrypt( "dynamic_fov" ), &strings::aimbot::dynamic_fov );

                    ImGui::Checkbox( encrypt( "filled_fov" ), &strings::aimbot::filled_fov );
                    ImGui::Checkbox( encrypt( "target_line" ), &strings::aimbot::target_line );
                    ImGui::SliderInt( encrypt( "smoothness" ), &strings::aimbot::smoothness, 2, 30 );
                    ImGui::SliderFloat( encrypt( "fov" ), &strings::aimbot::fov, 10, 1000 );
                    ImGui::SliderInt( encrypt( "fov_segments" ), &strings::aimbot::fov_segments, 5, 210 );

                    ImGui::Checkbox( encrypt( "triggerbot" ), &strings::aimbot::triggerbot );
                    if ( strings::aimbot::triggerbot ) {
                        ImGui::SameLine( );
                        widgets::hotkey( encrypt( "triggerbot_hotkey" ), strings::aimbot::triggerbot_hotkey );
                        ImGui::SliderInt( encrypt( "delay (ms)" ), &strings::aimbot::delay, 0, 3000 );
                    }

                    const char* bones[ ] = { encrypt( "head" ), encrypt( "neck" ), encrypt( "chest" ),
                        encrypt( "pelvis" ), encrypt( "base / bottom" ), encrypt( "closest" ) };
                    widgets::combo_box( encrypt( "target_bone" ), &strings::aimbot::target_bone, bones, IM_ARRAYSIZE( bones ) );

                    ImGui::Checkbox( encrypt( "ignore_invisible" ), &strings::aimbot::ignore_invisible );
                    ImGui::Checkbox( encrypt( "ignore_teammates" ), &strings::aimbot::ignore_teammates );
                    ImGui::Checkbox( encrypt( "ignore_dbno" ), &strings::aimbot::ignore_dbno );
                    ImGui::Checkbox( encrypt( "ignore_dying" ), &strings::aimbot::ignore_dying );
                }
                ImGui::EndTabItem( );
            }

            if ( ImGui::BeginTabItem( encrypt( "weapon_configs" ) ) ) {
                ImGui::Checkbox( encrypt( "enable" ), &strings::weapon_configs::enable );
                if ( strings::weapon_configs::enable ) {
                    const char* weapons[ ] = { encrypt( "smg / pistol" ), encrypt( "shotgun" ), encrypt( "assault_rifle" ), encrypt( "sniper_rifle" ),
                        encrypt( "other" ) };
                    static auto weapon = 0;
                    widgets::combo_box( encrypt( "weapon" ), &weapon, weapons, IM_ARRAYSIZE( weapons ) );
                    if ( weapon == 0 ) {
                        ImGui::SliderInt( encrypt( "smoothness" ), &strings::weapon_configs::smg.smoothness, 2, 30 );
                        ImGui::SliderFloat( encrypt( "fov" ), &strings::weapon_configs::smg.fov, 10, 1000 );
                        ImGui::SliderInt( encrypt( "fov_segments" ), &strings::weapon_configs::smg.fov_segments, 5, 210 );
                        ImGui::Checkbox( encrypt( "triggerbot" ), &strings::weapon_configs::smg.triggerbot );
                        if ( strings::weapon_configs::smg.triggerbot )
                            ImGui::SliderInt( encrypt( "delay (ms)" ), &strings::weapon_configs::smg.delay, 0, 3000 );

                        const char* bones[ ] = { encrypt( "head" ), encrypt( "neck" ), encrypt( "chest" ),
                            encrypt( "pelvis" ), encrypt( "base / bottom" ) };
                        widgets::combo_box( encrypt( "target_bone" ), &strings::weapon_configs::smg.target_bone, bones, IM_ARRAYSIZE( bones ) );
                    } else if ( weapon == 1 ) {
                        ImGui::SliderInt( encrypt( "smoothness" ), &strings::weapon_configs::shotgun.smoothness, 2, 30 );
                        ImGui::SliderFloat( encrypt( "fov" ), &strings::weapon_configs::shotgun.fov, 10, 1000 );
                        ImGui::SliderInt( encrypt( "fov_segments" ), &strings::weapon_configs::shotgun.fov_segments, 5, 210 );
                        ImGui::Checkbox( encrypt( "triggerbot" ), &strings::weapon_configs::shotgun.triggerbot );
                        if ( strings::weapon_configs::shotgun.triggerbot )
                            ImGui::SliderInt( encrypt( "delay (ms)" ), &strings::weapon_configs::shotgun.delay, 0, 3000 );

                        const char* bones[ ] = { encrypt( "head" ), encrypt( "neck" ), encrypt( "chest" ),
                            encrypt( "pelvis" ), encrypt( "base / bottom" ) };
                        widgets::combo_box( encrypt( "target_bone" ), &strings::weapon_configs::shotgun.target_bone, bones, IM_ARRAYSIZE( bones ) );
                    } else if ( weapon == 2 ) {
                        ImGui::SliderInt( encrypt( "smoothness" ), &strings::weapon_configs::assault_rifle.smoothness, 2, 30 );
                        ImGui::SliderFloat( encrypt( "fov" ), &strings::weapon_configs::assault_rifle.fov, 10, 1000 );
                        ImGui::SliderInt( encrypt( "fov_segments" ), &strings::weapon_configs::assault_rifle.fov_segments, 5, 210 );
                        ImGui::Checkbox( encrypt( "triggerbot" ), &strings::weapon_configs::assault_rifle.triggerbot );
                        if ( strings::weapon_configs::assault_rifle.triggerbot )
                            ImGui::SliderInt( encrypt( "delay (ms)" ), &strings::weapon_configs::assault_rifle.delay, 0, 3000 );

                        const char* bones[ ] = { encrypt( "head" ), encrypt( "neck" ), encrypt( "chest" ),
                            encrypt( "pelvis" ), encrypt( "base / bottom" ) };
                        widgets::combo_box( encrypt( "target_bone" ), &strings::weapon_configs::assault_rifle.target_bone, bones, IM_ARRAYSIZE( bones ) );
                    } else if ( weapon == 3 ) {
                        ImGui::SliderInt( encrypt( "smoothness" ), &strings::weapon_configs::sniper_rifle.smoothness, 2, 30 );
                        ImGui::SliderFloat( encrypt( "fov" ), &strings::weapon_configs::sniper_rifle.fov, 10, 1000 );
                        ImGui::SliderInt( encrypt( "fov_segments" ), &strings::weapon_configs::sniper_rifle.fov_segments, 5, 210 );
                        ImGui::Checkbox( encrypt( "triggerbot" ), &strings::weapon_configs::sniper_rifle.triggerbot );
                        if ( strings::weapon_configs::sniper_rifle.triggerbot )
                            ImGui::SliderInt( encrypt( "delay (ms)" ), &strings::weapon_configs::sniper_rifle.delay, 0, 3000 );

                        const char* bones[ ] = { encrypt( "head" ), encrypt( "neck" ), encrypt( "chest" ),
                            encrypt( "pelvis" ), encrypt( "base / bottom" ) };
                        widgets::combo_box( encrypt( "target_bone" ), &strings::weapon_configs::sniper_rifle.target_bone, bones, IM_ARRAYSIZE( bones ) );
                    } else if ( weapon == 4 ) {
                        ImGui::SliderInt( encrypt( "smoothness" ), &strings::weapon_configs::other.smoothness, 2, 30 );
                        ImGui::SliderFloat( encrypt( "fov" ), &strings::weapon_configs::other.fov, 10, 1000 );
                        ImGui::SliderInt( encrypt( "fov_segments" ), &strings::weapon_configs::other.fov_segments, 5, 210 );
                        ImGui::Checkbox( encrypt( "triggerbot" ), &strings::weapon_configs::other.triggerbot );
                        if ( strings::weapon_configs::other.triggerbot )
                            ImGui::SliderInt( encrypt( "delay (ms)" ), &strings::weapon_configs::other.delay, 0, 3000 );

                        const char* bones[ ] = { encrypt( "head" ), encrypt( "neck" ), encrypt( "chest" ),
                            encrypt( "pelvis" ), encrypt( "base / bottom" ) };
                        widgets::combo_box( encrypt( "target_bone" ), &strings::weapon_configs::other.target_bone, bones, IM_ARRAYSIZE( bones ) );
                    }
                }
                ImGui::EndTabItem( );
            }

            if ( ImGui::BeginTabItem( encrypt( "visuals" ) ) ) {
                ImGui::Checkbox( encrypt( "enable" ), &strings::visuals::enable );
                if ( strings::visuals::enable ) {
                    ImGui::Checkbox( encrypt( "skeleton" ), &strings::visuals::skeleton );
                    ImGui::Checkbox( encrypt( "box" ), &strings::visuals::box );
                    ImGui::Checkbox( encrypt( "filled_box" ), &strings::visuals::filled_box );
                    ImGui::Checkbox( encrypt( "distance" ), &strings::visuals::distance );
                    ImGui::Checkbox( encrypt( "display_name" ), &strings::visuals::display_name );

                    ImGui::Checkbox( encrypt( "visible_check" ), &strings::visuals::visible_check );
                    ImGui::Checkbox( encrypt( "ignore_teammates" ), &strings::visuals::ignore_teammates );
                    ImGui::Checkbox( encrypt( "ignore_dbno" ), &strings::visuals::ignore_dbno );
                    ImGui::Checkbox( encrypt( "ignore_dying" ), &strings::visuals::ignore_dying );
                }
                ImGui::EndTabItem( );
            }

            if ( ImGui::BeginTabItem( encrypt( "world" ) ) ) {
                ImGui::Checkbox( encrypt( "pickups" ), &strings::world::pickups );
                ImGui::EndTabItem( );
            }

            if ( ImGui::BeginTabItem( encrypt( "colors" ) ) ) {
                ImGui::TextColored( ImVec4( 1.f, 1.f, 1.f, 0.5 ), encrypt( "aimbot colors" ) );
                widgets::color_picker( encrypt( "fov_color" ), &strings::aimbot::fov_color );
                widgets::color_picker( encrypt( "filled_fov_color" ), &strings::aimbot::filled_fov_color );
                widgets::color_picker( encrypt( "target_line" ), &strings::aimbot::target_line_color );

                ImGui::Spacing( );

                ImGui::TextColored( ImVec4( 1.f, 1.f, 1.f, 0.5 ), encrypt( "visuals colors" ) );
                widgets::color_picker( encrypt( "skeleton_visible" ), &strings::visuals::skeleton_visible );
                widgets::color_picker( encrypt( "skeleton_invisible" ), &strings::visuals::skeleton_invisible );
                widgets::color_picker( encrypt( "box_visible" ), &strings::visuals::box_visible );
                widgets::color_picker( encrypt( "box_invisible" ), &strings::visuals::box_invisible );
                widgets::color_picker( encrypt( "filled_box_visible" ), &strings::visuals::filled_box_visible );
                widgets::color_picker( encrypt( "filled_box_invisible" ), &strings::visuals::filled_box_invisible );
                widgets::color_picker( encrypt( "distance_visible" ), &strings::visuals::distance_visible );
                widgets::color_picker( encrypt( "distance_invisible" ), &strings::visuals::distance_invisible );
                widgets::color_picker( encrypt( "display_name_visible" ), &strings::visuals::display_name_visible );
                widgets::color_picker( encrypt( "display_name_invisible" ), &strings::visuals::display_name_invisible );

                ImGui::Spacing( );

                ImGui::TextColored( ImVec4( 1.f, 1.f, 1.f, 0.5 ), encrypt( "misc colors" ) );
                widgets::color_picker( encrypt( "fov_outline_color" ), &strings::misc::fov_outline_color );
                widgets::color_picker( encrypt( "target_line_outline_color" ), &strings::misc::target_line_outline_color );
                widgets::color_picker( encrypt( "skeleton_outline_color" ), &strings::misc::skeleton_outline_color );
                widgets::color_picker( encrypt( "box_outline_color" ), &strings::misc::box_outline_color );
                widgets::color_picker( encrypt( "text_outline_color" ), &strings::misc::text_outline_color );
                ImGui::EndTabItem( );
            }

            if ( ImGui::BeginTabItem( encrypt( "misc" ) ) ) {
                ImGui::TextColored( ImVec4( 1.f, 1.f, 1.f, 0.5 ), encrypt( "performance" ) );
                ImGui::SliderInt( encrypt( "fps_limit" ), &strings::misc::fps_limit, 60, 10000 );
                ImGui::Spacing( );

                ImGui::TextColored( ImVec4( 1.f, 1.f, 1.f, 0.5 ), encrypt( "style" ) );
                ImGui::SliderFloat( encrypt( "fov_thickness" ), &strings::misc::fov_thickness, 0.5, 10 );
                ImGui::Checkbox( encrypt( "fov_outline" ), &strings::misc::fov_outline );
                ImGui::SliderFloat( encrypt( "fov_outline_thickness" ), &strings::misc::fov_outline_thickness, 0.5, 10 );

                ImGui::SliderFloat( encrypt( "target_line_thickness" ), &strings::misc::target_line_thickness, 0.5, 10 );
                ImGui::Checkbox( encrypt( "target_line_outline" ), &strings::misc::target_line_outline );
                ImGui::SliderFloat( encrypt( "target_line_outline_thickness" ), &strings::misc::target_line_outline_thickness, 0.5, 10 );

                ImGui::SliderFloat( encrypt( "skeleton_thickness" ), &strings::misc::skeleton_thickness, 0.5, 10 );
                ImGui::Checkbox( encrypt( "skeleton_outline" ), &strings::misc::skeleton_outline );
                ImGui::SliderFloat( encrypt( "skeleton_outline_thickness" ), &strings::misc::skeleton_outline_thickness, 0.5, 10 );

                ImGui::SliderFloat( encrypt( "box_thickness" ), &strings::misc::box_thickness, 0.5, 10 );
                ImGui::SliderFloat( encrypt( "box_rounding" ), &strings::misc::box_rounding, 0, 25 );
                ImGui::Checkbox( encrypt( "box_outline" ), &strings::misc::box_outline );
                ImGui::SliderFloat( encrypt( "box_outline_thickness" ), &strings::misc::box_outline_thickness, 0.5, 10 );

                ImGui::Checkbox( encrypt( "text_outline" ), &strings::misc::text_outline );
                ImGui::SliderFloat( encrypt( "text_outline_thickness" ), &strings::misc::text_outline_thickness, 0.5, 10 );
                ImGui::EndTabItem( );
            }

            if ( ImGui::BeginTabItem( encrypt( "debug" ) ) ) {
                ImGui::Text( encrypt( "screen_size x -> %.2f" ), render::screen_size.x );
                ImGui::Text( encrypt( "screen_size y -> %.2f" ), render::screen_size.y );

                ImGui::Text( encrypt( "eprocess -> 0x%p" ), request::eprocess );
                ImGui::Text( encrypt( "base_address -> 0x%p" ), request::base_address );
                ImGui::Text( encrypt( "directory_table_base -> 0x%p" ), request::directory_table_base );

                ImGui::Text( encrypt( "uworld -> 0x%p" ), world::current_world.uworld );
                ImGui::Text( encrypt( "levels -> 0x%p" ), world::current_world.levels.data( ) );
                ImGui::Text( encrypt( "owning_game_instance -> 0x%p" ), world::current_world.owning_game_instance );
                ImGui::Text( encrypt( "local_player -> 0x%p" ), world::current_world.local_player );
                ImGui::Text( encrypt( "player_controller -> 0x%p" ), world::current_world.player_controller );
                ImGui::Text( encrypt( "acknowledged_pawn -> 0x%p" ), world::current_world.acknowledged_pawn );
                ImGui::Text( encrypt( "player_state -> 0x%p" ), world::current_world.player_state );

                ImGui::Text( encrypt( "world_time_seconds -> %.2f" ), world::current_world.world_time_seconds );
                ImGui::Text( encrypt( "server_world_time -> %.2f" ), world::current_world.server_world_time );
                ImGui::Text( encrypt( "current_weapon -> 0x%p" ), world::current_world.current_weapon );
                ImGui::Text( encrypt( "weapon_core_animation -> %i" ), world::current_world.weapon_core_animation );
                ImGui::Text( encrypt( "targeted_fort_pawn -> %i" ), world::current_world.targeted_fort_pawn );

                ImGui::Text( encrypt( "view_matrix -> 0x%p" ), camera::view_matrix );
                ImGui::Text( encrypt( "camera location x -> %.2f" ), camera::location.x );
                ImGui::Text( encrypt( "camera location y -> %.2f" ), camera::location.y );
                ImGui::Text( encrypt( "camera location z -> %.2f" ), camera::location.z );

                ImGui::Text( encrypt( "camera rotation yaw -> %.2f" ), camera::rotation.yaw );
                ImGui::Text( encrypt( "camera rotation pitch -> %.2f" ), camera::rotation.pitch );
                ImGui::Text( encrypt( "camera rotation roll -> %.2f" ), camera::rotation.roll );

                ImGui::Text( encrypt( "camera fov -> %.2f" ), camera::fov );
                ImGui::EndTabItem( );
            }

            ImGui::EndTabBar( );
        }
        ImGui::End( );
    } catch ( ... ) { }
}