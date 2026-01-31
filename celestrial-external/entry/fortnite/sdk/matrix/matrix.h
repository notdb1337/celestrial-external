#pragma once
#include <windows.h>
#include <d3d9types.h>

#include <entry/fortnite/sdk/structs/structs.h>

namespace sdk::matrix {
	D3DMATRIX matrix_multiplication( const D3DMATRIX& matrix1, const D3DMATRIX& matrix2 );
	D3DMATRIX create_rotation_matrix( const sdk::structs::frotator& rotation );
}