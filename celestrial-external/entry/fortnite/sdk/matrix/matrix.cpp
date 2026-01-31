#include <entry/fortnite/sdk/matrix/matrix.h>

D3DMATRIX sdk::matrix::matrix_multiplication( const D3DMATRIX& matrix1, const D3DMATRIX& matrix2 ) {
	D3DMATRIX result{};

	result._11 = matrix1._11 * matrix2._11 + matrix1._12 * matrix2._21 + matrix1._13 * matrix2._31 + matrix1._14 * matrix2._41;
	result._12 = matrix1._11 * matrix2._12 + matrix1._12 * matrix2._22 + matrix1._13 * matrix2._32 + matrix1._14 * matrix2._42;
	result._13 = matrix1._11 * matrix2._13 + matrix1._12 * matrix2._23 + matrix1._13 * matrix2._33 + matrix1._14 * matrix2._43;
	result._14 = matrix1._11 * matrix2._14 + matrix1._12 * matrix2._24 + matrix1._13 * matrix2._34 + matrix1._14 * matrix2._44;

	result._21 = matrix1._21 * matrix2._11 + matrix1._22 * matrix2._21 + matrix1._23 * matrix2._31 + matrix1._24 * matrix2._41;
	result._22 = matrix1._21 * matrix2._12 + matrix1._22 * matrix2._22 + matrix1._23 * matrix2._32 + matrix1._24 * matrix2._42;
	result._23 = matrix1._21 * matrix2._13 + matrix1._22 * matrix2._23 + matrix1._23 * matrix2._33 + matrix1._24 * matrix2._43;
	result._24 = matrix1._21 * matrix2._14 + matrix1._22 * matrix2._24 + matrix1._23 * matrix2._34 + matrix1._24 * matrix2._44;

	result._31 = matrix1._31 * matrix2._11 + matrix1._32 * matrix2._21 + matrix1._33 * matrix2._31 + matrix1._34 * matrix2._41;
	result._32 = matrix1._31 * matrix2._12 + matrix1._32 * matrix2._22 + matrix1._33 * matrix2._32 + matrix1._34 * matrix2._42;
	result._33 = matrix1._31 * matrix2._13 + matrix1._32 * matrix2._23 + matrix1._33 * matrix2._33 + matrix1._34 * matrix2._43;
	result._34 = matrix1._31 * matrix2._14 + matrix1._32 * matrix2._24 + matrix1._33 * matrix2._34 + matrix1._34 * matrix2._44;

	result._41 = matrix1._41 * matrix2._11 + matrix1._42 * matrix2._21 + matrix1._43 * matrix2._31 + matrix1._44 * matrix2._41;
	result._42 = matrix1._41 * matrix2._12 + matrix1._42 * matrix2._22 + matrix1._43 * matrix2._32 + matrix1._44 * matrix2._42;
	result._43 = matrix1._41 * matrix2._13 + matrix1._42 * matrix2._23 + matrix1._43 * matrix2._33 + matrix1._44 * matrix2._43;
	result._44 = matrix1._41 * matrix2._14 + matrix1._42 * matrix2._24 + matrix1._43 * matrix2._34 + matrix1._44 * matrix2._44;

	return result;
}

D3DMATRIX sdk::matrix::create_rotation_matrix( const sdk::structs::frotator& rotation ) {
	auto rad_x = rotation.pitch * float( std::numbers::pi ) / 180.f;
	auto rad_y = rotation.yaw * float( std::numbers::pi ) / 180.f;
	auto rad_z = rotation.roll * float( std::numbers::pi ) / 180.f;

	auto sp = sinf( rad_x ), cp = cosf( rad_x );
	auto sy = sinf( rad_y ), cy = cosf( rad_y );
	auto sr = sinf( rad_z ), cr = cosf( rad_z );

	D3DMATRIX matrix{};
	matrix.m[ 0 ][ 0 ] = cp * cy;
	matrix.m[ 0 ][ 1 ] = cp * sy;
	matrix.m[ 0 ][ 2 ] = sp;
	matrix.m[ 0 ][ 3 ] = 0.f;

	matrix.m[ 1 ][ 0 ] = sr * sp * cy - cr * sy;
	matrix.m[ 1 ][ 1 ] = sr * sp * sy + cr * cy;
	matrix.m[ 1 ][ 2 ] = -sr * cp;
	matrix.m[ 1 ][ 3 ] = 0.f;

	matrix.m[ 2 ][ 0 ] = -( cr * sp * cy + sr * sy );
	matrix.m[ 2 ][ 1 ] = cy * sr - cr * sp * sy;
	matrix.m[ 2 ][ 2 ] = cr * cp;
	matrix.m[ 2 ][ 3 ] = 0.f;

	matrix.m[ 3 ][ 0 ] = matrix.m[ 3 ][ 1 ] = matrix.m[ 3 ][ 2 ] = 0.0f;
	matrix.m[ 3 ][ 3 ] = 1.0f;

	return matrix;
}