#include <entry/std/crt/crt.h>

std::int32_t std::crt::strcmp( const char* string, const char* string_cmp ) {
    while ( *string != '\0' ) {
        if ( *string != *string_cmp )
            break;
        string++;
        string_cmp++;
    }
    return *string - *string_cmp;
}

std::int32_t std::crt::stricmp( const char* s1, const char* s2 ) {
    if ( !s1 || !s2 )
        return ( s1 == s2 ) ? 0 : ( s1 ? 1 : -1 );

    while ( *s1 && *s2 ) {
        auto c1 = *s1;
        auto c2 = *s2;

        if ( c1 >= 'A' && c1 <= 'Z' ) 
            c1 += 'a' - 'A';
        if ( c2 >= 'A' && c2 <= 'Z' )
            c2 += 'a' - 'A';

        if ( c1 != c2 )
            return ( std::uint8_t )c1 - ( std::uint8_t )c2;

        s1++;
        s2++;
    }

    return ( std::uint8_t )*s1 - ( std::uint8_t )*s2;
}

std::int32_t std::crt::strnicmp( const char* s1, const char* s2, std::uint64_t n ) {
    auto to_lower = [ ] ( std::uint8_t c ) -> std::uint8_t {
        return ( c >= 'A' && c <= 'Z' ) ? ( c + ( 'a' - 'A' ) ) : c;
        };

    for ( std::uint64_t i = 0; i < n; ++i ) {
        auto c1 = static_cast< std::uint8_t >( s1[ i ] );
        auto c2 = static_cast< std::uint8_t >( s2[ i ] );
        if ( c1 == '\0' && c2 == '\0' )
            return 0;

        c1 = to_lower( c1 );
        c2 = to_lower( c2 );

        if ( c1 < c2 )
            return -1;
        else if ( c1 > c2 )
            return 1;
    }
    return 0;
}

std::uint64_t std::crt::strlen( const char* str ) {
    auto start = str;
    while ( *str )
        ++str;
    return static_cast< std::uint64_t >( str - start );
}

const char* std::crt::strstr( const char* haystack, const char* needle ) {
    if ( !*needle )
        return haystack;

    for ( ; *haystack; ++haystack ) {
        const char* h = haystack;
        const char* n = needle;

        while ( *h && *n && ( *h == *n ) ) {
            ++h;
            ++n;
        }

        if ( !*n )
            return haystack;
    }
    return nullptr;
}

std::uint16_t* std::crt::wcsstr( const std::uint16_t* haystack, const std::uint16_t* needle ) {
    if ( !*needle )
        return const_cast< std::uint16_t* >( haystack );

    for ( ; *haystack; ++haystack ) {
        const std::uint16_t* h = haystack;
        const std::uint16_t* n = needle;

        while ( *h && *n && *h == *n ) {
            ++h;
            ++n;
        }

        if ( !*n )
            return ( std::uint16_t* )haystack;
    }

    return 0;
}

std::uint64_t std::crt::wcslen( const std::uint16_t* str ) {
    const std::uint16_t* ptr = str;
    while ( *ptr != 0 )
        ptr++;
    return ptr - str;
}