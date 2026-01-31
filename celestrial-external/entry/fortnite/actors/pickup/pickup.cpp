#include <entry/fortnite/actors/pickup/pickup.h>

std::string actors::pickup::get_item_name( sdk::structs::pickup current_pickup ) {
	try {
		auto item_name = read<std::uint64_t>( current_pickup.pickup_item_definition + sdk::offsets::item_name );
		if ( item_name ) {
			const auto& src = read<std::uint64_t>( item_name + 0x20 );
			if ( src ) {
				const auto& size = read<std::int32_t>( item_name + 0x28 );
				if ( size > 0 && size < 100 ) {
					std::unique_ptr<wchar_t[ ]> dst( new ( std::nothrow ) wchar_t[ size ] );

					request::read_physical_address( src, dst.get( ), size * sizeof( wchar_t ) );

					std::wstring wstr( dst.get( ) );
					std::string str( wstr.begin( ), wstr.end( ) );

					str.erase( str.begin( ), std::find_if( str.begin( ), str.end( ), [ ] ( std::uint8_t ch ) {
						return !std::isspace( ch );
						} ) );

					str.erase( std::find_if( str.rbegin( ), str.rend( ), [ ] ( std::uint8_t ch ) {
						return !std::isspace( ch ) && ch != '\0';
						} ).base( ), str.end( ) );

					return str;
				}
			}
		}

		return encrypt( "unknown" );
	} catch ( ... ) { }
}