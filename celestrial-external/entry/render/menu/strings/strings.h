#include <Windows.h>
#include <imgui.h>

namespace render::menu::strings {
	namespace weapon_configs {
		struct weapon_config {
			int smoothness = 5;
			float fov = 120;
			int fov_segments = 110;

			bool triggerbot = false;
			int delay = 0;

			int target_bone = 0;
		};

		inline bool enable = false;

		inline weapon_config smg;
		inline weapon_config shotgun;
		inline weapon_config assault_rifle;
		inline weapon_config sniper_rifle;
		inline weapon_config other;
	}

	namespace aimbot {
		inline bool enable = false;
		inline int aimbot_hotkey = VK_RBUTTON;

		inline bool bezier_curve = false;
		inline int curve_points = 3;
		inline float curve_strength = 0.15f;

		inline bool prediction = false;
		inline bool show_fov = false;
		inline bool dynamic_fov = true;
		inline bool filled_fov = false;
		inline bool target_line = false;
		inline int smoothness = 5;
		inline float fov = 10;
		inline int fov_segments = 110;

		inline bool triggerbot = false;
		inline int triggerbot_hotkey = VK_CAPITAL;
		inline int delay = 0;

		inline int target_bone = 0;

		inline bool ignore_invisible = false;
		inline bool ignore_teammates = false;
		inline bool ignore_dbno = false;
		inline bool ignore_dying = false;

		inline ImVec4 fov_color = { 1.f, 1.f, 1.f, 1.f };
		inline ImVec4 filled_fov_color = { 0.f, 0.f, 0.f, 0.7f };
		inline ImVec4 target_line_color = { 1.f, 1.f, 1.f, 1.f };
	}

	namespace visuals {
		inline bool enable = false;
		inline bool skeleton = false;
		inline bool box = false;
		inline bool filled_box = false;
		inline bool distance = false;
		inline bool display_name = false;

		inline bool visible_check = false;
		inline bool ignore_teammates = false;
		inline bool ignore_dbno = false;
		inline bool ignore_dying = false;

		inline ImVec4 skeleton_visible = { 1.f, 1.f, 1.f, 1.f };
		inline ImVec4 skeleton_invisible = { 1.f, 1.f, 1.f, 1.f };
		inline ImVec4 box_visible = { 1.f, 1.f, 1.f, 1.f };
		inline ImVec4 box_invisible = { 1.f, 1.f, 1.f, 1.f };
		inline ImVec4 filled_box_visible = { 0.f, 0.f, 0.f, 0.7f };
		inline ImVec4 filled_box_invisible = { 0.f, 0.f, 0.f, 0.7f };

		inline ImVec4 distance_visible = { 1.f, 1.f, 1.f, 1.f };
		inline ImVec4 distance_invisible = { 1.f, 1.f, 1.f, 1.f };

		inline ImVec4 display_name_visible = { 1.f, 1.f, 1.f, 1.f };
		inline ImVec4 display_name_invisible = { 1.f, 1.f, 1.f, 1.f };
	}

	namespace world {
		inline bool pickups = false;
	}

	namespace misc {
		inline int fps_limit = 3000;

		inline float fov_thickness = 1.f;
		inline bool fov_outline = false;
		inline ImVec4 fov_outline_color = { 0.f, 0.f, 0.f, 1.f };
		inline float fov_outline_thickness = 1.f;

		inline float target_line_thickness = 1.f;
		inline bool target_line_outline = false;
		inline ImVec4 target_line_outline_color = { 0.f, 0.f, 0.f, 1.f };
		inline float target_line_outline_thickness = 1.f;

		inline float skeleton_thickness = 1.f;
		inline bool skeleton_outline = false;
		inline ImVec4 skeleton_outline_color = { 0.f, 0.f, 0.f, 1.f };
		inline float skeleton_outline_thickness = 1.f;

		inline float box_thickness = 1.f;
		inline float box_rounding = 0.f;
		inline bool box_outline = false;
		inline ImVec4 box_outline_color = { 0.f, 0.f, 0.f, 1.f };
		inline float box_outline_thickness = 1.f;

		inline bool text_outline = false;
		inline ImVec4 text_outline_color = { 0.f, 0.f, 0.f, 1.f };
		inline float text_outline_thickness = 1.f;
	}
}