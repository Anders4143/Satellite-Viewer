build/src/main.o: src/main.cpp dependencies/include/imgui/imgui.h \
  dependencies/include/imgui/imconfig.h \
  dependencies/include/imgui/backends/imgui_impl_glfw.h \
  dependencies/include/imgui/backends/imgui_impl_opengl3.h \
  dependencies/include/glad/glad.h \
  dependencies/include/KHR/khrplatform.h \
  dependencies/include/GLFW/glfw3.h dependencies/include/Eigen/Core \
  dependencies/include/Eigen/src/Core/util/DisableStupidWarnings.h \
  dependencies/include/Eigen/src/Core/util/Macros.h \
  dependencies/include/Eigen/src/Core/util/ConfigureVectorization.h \
  dependencies/include/Eigen/src/Core/util/MKL_support.h \
  dependencies/include/Eigen/src/Core/util/Constants.h \
  dependencies/include/Eigen/src/Core/util/Meta.h \
  dependencies/include/Eigen/src/Core/util/ForwardDeclarations.h \
  dependencies/include/Eigen/src/Core/util/StaticAssert.h \
  dependencies/include/Eigen/src/Core/util/XprHelper.h \
  dependencies/include/Eigen/src/Core/util/Memory.h \
  dependencies/include/Eigen/src/Core/util/IntegralConstant.h \
  dependencies/include/Eigen/src/Core/util/SymbolicIndex.h \
  dependencies/include/Eigen/src/Core/NumTraits.h \
  dependencies/include/Eigen/src/Core/MathFunctions.h \
  dependencies/include/Eigen/src/Core/GenericPacketMath.h \
  dependencies/include/Eigen/src/Core/MathFunctionsImpl.h \
  dependencies/include/Eigen/src/Core/arch/Default/ConjHelper.h \
  dependencies/include/Eigen/src/Core/arch/Default/Half.h \
  dependencies/include/Eigen/src/Core/arch/Default/BFloat16.h \
  dependencies/include/Eigen/src/Core/arch/Default/TypeCasting.h \
  dependencies/include/Eigen/src/Core/arch/Default/GenericPacketMathFunctionsFwd.h \
  dependencies/include/Eigen/src/Core/arch/SSE/PacketMath.h \
  dependencies/include/Eigen/src/Core/arch/SSE/TypeCasting.h \
  dependencies/include/Eigen/src/Core/arch/SSE/MathFunctions.h \
  dependencies/include/Eigen/src/Core/arch/SSE/Complex.h \
  dependencies/include/Eigen/src/Core/arch/Default/Settings.h \
  dependencies/include/Eigen/src/Core/arch/Default/GenericPacketMathFunctions.h \
  dependencies/include/Eigen/src/Core/functors/TernaryFunctors.h \
  dependencies/include/Eigen/src/Core/functors/BinaryFunctors.h \
  dependencies/include/Eigen/src/Core/functors/UnaryFunctors.h \
  dependencies/include/Eigen/src/Core/functors/NullaryFunctors.h \
  dependencies/include/Eigen/src/Core/functors/StlFunctors.h \
  dependencies/include/Eigen/src/Core/functors/AssignmentFunctors.h \
  dependencies/include/Eigen/src/Core/util/IndexedViewHelper.h \
  dependencies/include/Eigen/src/Core/util/ReshapedHelper.h \
  dependencies/include/Eigen/src/Core/ArithmeticSequence.h \
  dependencies/include/Eigen/src/Core/IO.h \
  dependencies/include/Eigen/src/Core/DenseCoeffsBase.h \
  dependencies/include/Eigen/src/Core/DenseBase.h \
  dependencies/include/Eigen/src/Core/../plugins/CommonCwiseUnaryOps.h \
  dependencies/include/Eigen/src/Core/../plugins/BlockMethods.h \
  dependencies/include/Eigen/src/Core/../plugins/IndexedViewMethods.h \
  dependencies/include/Eigen/src/Core/../plugins/ReshapedMethods.h \
  dependencies/include/Eigen/src/Core/MatrixBase.h \
  dependencies/include/Eigen/src/Core/../plugins/CommonCwiseBinaryOps.h \
  dependencies/include/Eigen/src/Core/../plugins/MatrixCwiseUnaryOps.h \
  dependencies/include/Eigen/src/Core/../plugins/MatrixCwiseBinaryOps.h \
  dependencies/include/Eigen/src/Core/EigenBase.h \
  dependencies/include/Eigen/src/Core/Product.h \
  dependencies/include/Eigen/src/Core/CoreEvaluators.h \
  dependencies/include/Eigen/src/Core/AssignEvaluator.h \
  dependencies/include/Eigen/src/Core/Assign.h \
  dependencies/include/Eigen/src/Core/ArrayBase.h \
  dependencies/include/Eigen/src/Core/../plugins/ArrayCwiseUnaryOps.h \
  dependencies/include/Eigen/src/Core/../plugins/ArrayCwiseBinaryOps.h \
  dependencies/include/Eigen/src/Core/util/BlasUtil.h \
  dependencies/include/Eigen/src/Core/DenseStorage.h \
  dependencies/include/Eigen/src/Core/NestByValue.h \
  dependencies/include/Eigen/src/Core/ReturnByValue.h \
  dependencies/include/Eigen/src/Core/NoAlias.h \
  dependencies/include/Eigen/src/Core/PlainObjectBase.h \
  dependencies/include/Eigen/src/Core/Matrix.h \
  dependencies/include/Eigen/src/Core/Array.h \
  dependencies/include/Eigen/src/Core/CwiseTernaryOp.h \
  dependencies/include/Eigen/src/Core/CwiseBinaryOp.h \
  dependencies/include/Eigen/src/Core/CwiseUnaryOp.h \
  dependencies/include/Eigen/src/Core/CwiseNullaryOp.h \
  dependencies/include/Eigen/src/Core/CwiseUnaryView.h \
  dependencies/include/Eigen/src/Core/SelfCwiseBinaryOp.h \
  dependencies/include/Eigen/src/Core/Dot.h \
  dependencies/include/Eigen/src/Core/StableNorm.h \
  dependencies/include/Eigen/src/Core/Stride.h \
  dependencies/include/Eigen/src/Core/MapBase.h \
  dependencies/include/Eigen/src/Core/Map.h \
  dependencies/include/Eigen/src/Core/Ref.h \
  dependencies/include/Eigen/src/Core/Block.h \
  dependencies/include/Eigen/src/Core/VectorBlock.h \
  dependencies/include/Eigen/src/Core/IndexedView.h \
  dependencies/include/Eigen/src/Core/Reshaped.h \
  dependencies/include/Eigen/src/Core/Transpose.h \
  dependencies/include/Eigen/src/Core/DiagonalMatrix.h \
  dependencies/include/Eigen/src/Core/Diagonal.h \
  dependencies/include/Eigen/src/Core/DiagonalProduct.h \
  dependencies/include/Eigen/src/Core/Redux.h \
  dependencies/include/Eigen/src/Core/Visitor.h \
  dependencies/include/Eigen/src/Core/Fuzzy.h \
  dependencies/include/Eigen/src/Core/Swap.h \
  dependencies/include/Eigen/src/Core/CommaInitializer.h \
  dependencies/include/Eigen/src/Core/GeneralProduct.h \
  dependencies/include/Eigen/src/Core/Solve.h \
  dependencies/include/Eigen/src/Core/Inverse.h \
  dependencies/include/Eigen/src/Core/SolverBase.h \
  dependencies/include/Eigen/src/Core/PermutationMatrix.h \
  dependencies/include/Eigen/src/Core/Transpositions.h \
  dependencies/include/Eigen/src/Core/TriangularMatrix.h \
  dependencies/include/Eigen/src/Core/SelfAdjointView.h \
  dependencies/include/Eigen/src/Core/products/GeneralBlockPanelKernel.h \
  dependencies/include/Eigen/src/Core/products/Parallelizer.h \
  dependencies/include/Eigen/src/Core/ProductEvaluators.h \
  dependencies/include/Eigen/src/Core/products/GeneralMatrixVector.h \
  dependencies/include/Eigen/src/Core/products/GeneralMatrixMatrix.h \
  dependencies/include/Eigen/src/Core/SolveTriangular.h \
  dependencies/include/Eigen/src/Core/products/GeneralMatrixMatrixTriangular.h \
  dependencies/include/Eigen/src/Core/products/SelfadjointMatrixVector.h \
  dependencies/include/Eigen/src/Core/products/SelfadjointMatrixMatrix.h \
  dependencies/include/Eigen/src/Core/products/SelfadjointProduct.h \
  dependencies/include/Eigen/src/Core/products/SelfadjointRank2Update.h \
  dependencies/include/Eigen/src/Core/products/TriangularMatrixVector.h \
  dependencies/include/Eigen/src/Core/products/TriangularMatrixMatrix.h \
  dependencies/include/Eigen/src/Core/products/TriangularSolverMatrix.h \
  dependencies/include/Eigen/src/Core/products/TriangularSolverVector.h \
  dependencies/include/Eigen/src/Core/BandMatrix.h \
  dependencies/include/Eigen/src/Core/CoreIterators.h \
  dependencies/include/Eigen/src/Core/ConditionEstimator.h \
  dependencies/include/Eigen/src/Core/BooleanRedux.h \
  dependencies/include/Eigen/src/Core/Select.h \
  dependencies/include/Eigen/src/Core/VectorwiseOp.h \
  dependencies/include/Eigen/src/Core/PartialReduxEvaluator.h \
  dependencies/include/Eigen/src/Core/Random.h \
  dependencies/include/Eigen/src/Core/Replicate.h \
  dependencies/include/Eigen/src/Core/Reverse.h \
  dependencies/include/Eigen/src/Core/ArrayWrapper.h \
  dependencies/include/Eigen/src/Core/StlIterators.h \
  dependencies/include/Eigen/src/Core/GlobalFunctions.h \
  dependencies/include/Eigen/src/Core/util/ReenableStupidWarnings.h \
  dependencies/include/glm/glm.hpp \
  dependencies/include/glm/detail/_fixes.hpp \
  dependencies/include/glm/detail/setup.hpp \
  dependencies/include/glm/detail/../simd/platform.h \
  dependencies/include/glm/fwd.hpp \
  dependencies/include/glm/detail/qualifier.hpp \
  dependencies/include/glm/vec2.hpp \
  dependencies/include/glm/./ext/vector_bool2.hpp \
  dependencies/include/glm/./ext/../detail/type_vec2.hpp \
  dependencies/include/glm/./ext/../detail/qualifier.hpp \
  dependencies/include/glm/./ext/../detail/type_vec2.inl \
  dependencies/include/glm/./ext/../detail/./compute_vector_relational.hpp \
  dependencies/include/glm/./ext/../detail/./setup.hpp \
  dependencies/include/glm/./ext/vector_bool2_precision.hpp \
  dependencies/include/glm/./ext/vector_float2.hpp \
  dependencies/include/glm/./ext/vector_float2_precision.hpp \
  dependencies/include/glm/./ext/vector_double2.hpp \
  dependencies/include/glm/./ext/vector_double2_precision.hpp \
  dependencies/include/glm/./ext/vector_int2.hpp \
  dependencies/include/glm/./ext/vector_int2_sized.hpp \
  dependencies/include/glm/./ext/../ext/vector_int2.hpp \
  dependencies/include/glm/./ext/../ext/scalar_int_sized.hpp \
  dependencies/include/glm/./ext/../ext/../detail/setup.hpp \
  dependencies/include/glm/./ext/vector_uint2.hpp \
  dependencies/include/glm/./ext/vector_uint2_sized.hpp \
  dependencies/include/glm/./ext/../ext/vector_uint2.hpp \
  dependencies/include/glm/./ext/../ext/scalar_uint_sized.hpp \
  dependencies/include/glm/vec3.hpp \
  dependencies/include/glm/./ext/vector_bool3.hpp \
  dependencies/include/glm/./ext/../detail/type_vec3.hpp \
  dependencies/include/glm/./ext/../detail/type_vec3.inl \
  dependencies/include/glm/./ext/../detail/compute_vector_relational.hpp \
  dependencies/include/glm/./ext/vector_bool3_precision.hpp \
  dependencies/include/glm/./ext/vector_float3.hpp \
  dependencies/include/glm/./ext/vector_float3_precision.hpp \
  dependencies/include/glm/./ext/vector_double3.hpp \
  dependencies/include/glm/./ext/vector_double3_precision.hpp \
  dependencies/include/glm/./ext/vector_int3.hpp \
  dependencies/include/glm/./ext/vector_int3_sized.hpp \
  dependencies/include/glm/./ext/../ext/vector_int3.hpp \
  dependencies/include/glm/./ext/vector_uint3.hpp \
  dependencies/include/glm/./ext/vector_uint3_sized.hpp \
  dependencies/include/glm/./ext/../ext/vector_uint3.hpp \
  dependencies/include/glm/vec4.hpp \
  dependencies/include/glm/./ext/vector_bool4.hpp \
  dependencies/include/glm/./ext/../detail/type_vec4.hpp \
  dependencies/include/glm/./ext/../detail/type_vec4.inl \
  dependencies/include/glm/./ext/vector_bool4_precision.hpp \
  dependencies/include/glm/./ext/vector_float4.hpp \
  dependencies/include/glm/./ext/vector_float4_precision.hpp \
  dependencies/include/glm/./ext/vector_double4.hpp \
  dependencies/include/glm/./ext/vector_double4_precision.hpp \
  dependencies/include/glm/./ext/../detail/setup.hpp \
  dependencies/include/glm/./ext/vector_int4.hpp \
  dependencies/include/glm/./ext/vector_int4_sized.hpp \
  dependencies/include/glm/./ext/../ext/vector_int4.hpp \
  dependencies/include/glm/./ext/vector_uint4.hpp \
  dependencies/include/glm/./ext/vector_uint4_sized.hpp \
  dependencies/include/glm/./ext/../ext/vector_uint4.hpp \
  dependencies/include/glm/mat2x2.hpp \
  dependencies/include/glm/./ext/matrix_double2x2.hpp \
  dependencies/include/glm/./ext/../detail/type_mat2x2.hpp \
  dependencies/include/glm/./ext/../detail/type_mat2x2.inl \
  dependencies/include/glm/./ext/../detail/../matrix.hpp \
  dependencies/include/glm/./ext/../detail/../detail/qualifier.hpp \
  dependencies/include/glm/./ext/../detail/../detail/setup.hpp \
  dependencies/include/glm/./ext/../detail/../vec2.hpp \
  dependencies/include/glm/./ext/../detail/../vec3.hpp \
  dependencies/include/glm/./ext/../detail/../vec4.hpp \
  dependencies/include/glm/./ext/../detail/../mat2x2.hpp \
  dependencies/include/glm/./ext/../detail/../mat2x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double2x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_vec2.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_vec3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x3.inl \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double2x3_precision.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float2x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float2x3_precision.hpp \
  dependencies/include/glm/./ext/../detail/../mat2x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double2x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_vec4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x4.inl \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double2x4_precision.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float2x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float2x4_precision.hpp \
  dependencies/include/glm/./ext/../detail/../mat3x2.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x2.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x2.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x2.inl \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x2_precision.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x2.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x2_precision.hpp \
  dependencies/include/glm/./ext/../detail/../mat3x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x3.inl \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/../matrix.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x3_precision.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x3_precision.hpp \
  dependencies/include/glm/./ext/../detail/../mat3x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x4.inl \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x4_precision.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x4_precision.hpp \
  dependencies/include/glm/./ext/../detail/../mat4x2.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x2.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x2.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x2.inl \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x2_precision.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x2.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x2_precision.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x2.hpp \
  dependencies/include/glm/./ext/../detail/../mat4x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x3.inl \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x3_precision.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x3.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x3_precision.hpp \
  dependencies/include/glm/./ext/../detail/../mat4x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x4.inl \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x4_precision.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x4.hpp \
  dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x4_precision.hpp \
  dependencies/include/glm/./ext/../detail/../detail/func_matrix.inl \
  dependencies/include/glm/./ext/../detail/../detail/../geometric.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/type_vec3.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/func_geometric.inl \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../exponential.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec1.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/qualifier.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec1.inl \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/./compute_vector_relational.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec2.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec3.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec4.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/func_exponential.inl \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/../vector_relational.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/../detail/qualifier.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/../detail/setup.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/../detail/func_vector_relational.inl \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/_vectorize.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../common.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/_fixes.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/func_common.inl \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/compute_common.hpp \
  dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/setup.hpp \
  dependencies/include/glm/./ext/matrix_double2x2_precision.hpp \
  dependencies/include/glm/./ext/matrix_float2x2.hpp \
  dependencies/include/glm/./ext/matrix_float2x2_precision.hpp \
  dependencies/include/glm/mat2x3.hpp \
  dependencies/include/glm/mat2x4.hpp \
  dependencies/include/glm/mat3x2.hpp \
  dependencies/include/glm/mat3x3.hpp \
  dependencies/include/glm/mat3x4.hpp \
  dependencies/include/glm/mat4x2.hpp \
  dependencies/include/glm/mat4x3.hpp \
  dependencies/include/glm/mat4x4.hpp \
  dependencies/include/glm/trigonometric.hpp \
  dependencies/include/glm/detail/func_trigonometric.inl \
  dependencies/include/glm/detail/_vectorize.hpp \
  dependencies/include/glm/exponential.hpp \
  dependencies/include/glm/common.hpp \
  dependencies/include/glm/packing.hpp \
  dependencies/include/glm/detail/func_packing.inl \
  dependencies/include/glm/detail/../common.hpp \
  dependencies/include/glm/detail/type_half.hpp \
  dependencies/include/glm/detail/type_half.inl \
  dependencies/include/glm/geometric.hpp \
  dependencies/include/glm/matrix.hpp \
  dependencies/include/glm/vector_relational.hpp \
  dependencies/include/glm/integer.hpp \
  dependencies/include/glm/detail/func_integer.inl \
  dependencies/include/glm/gtc/matrix_transform.hpp \
  dependencies/include/glm/gtc/../mat4x4.hpp \
  dependencies/include/glm/gtc/../vec2.hpp \
  dependencies/include/glm/gtc/../vec3.hpp \
  dependencies/include/glm/gtc/../vec4.hpp \
  dependencies/include/glm/gtc/../ext/matrix_projection.hpp \
  dependencies/include/glm/gtc/../ext/../gtc/constants.hpp \
  dependencies/include/glm/gtc/../ext/../gtc/../ext/scalar_constants.hpp \
  dependencies/include/glm/gtc/../ext/../gtc/../ext/../detail/setup.hpp \
  dependencies/include/glm/gtc/../ext/../gtc/../ext/scalar_constants.inl \
  dependencies/include/glm/gtc/../ext/../gtc/constants.inl \
  dependencies/include/glm/gtc/../ext/../geometric.hpp \
  dependencies/include/glm/gtc/../ext/../trigonometric.hpp \
  dependencies/include/glm/gtc/../ext/../matrix.hpp \
  dependencies/include/glm/gtc/../ext/matrix_projection.inl \
  dependencies/include/glm/gtc/../ext/matrix_clip_space.hpp \
  dependencies/include/glm/gtc/../ext/../ext/scalar_constants.hpp \
  dependencies/include/glm/gtc/../ext/matrix_clip_space.inl \
  dependencies/include/glm/gtc/../ext/matrix_transform.hpp \
  dependencies/include/glm/gtc/../ext/matrix_transform.inl \
  dependencies/include/glm/gtc/matrix_transform.inl \
  dependencies/include/glm/gtc/../geometric.hpp \
  dependencies/include/glm/gtc/../trigonometric.hpp \
  dependencies/include/glm/gtc/../matrix.hpp \
  dependencies/include/glm/gtc/type_ptr.hpp \
  dependencies/include/glm/gtc/../gtc/quaternion.hpp \
  dependencies/include/glm/gtc/../gtc/../gtc/constants.hpp \
  dependencies/include/glm/gtc/../gtc/../gtc/matrix_transform.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_relational.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/qualifier.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_relational.inl \
  dependencies/include/glm/gtc/../gtc/../ext/../vector_relational.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../common.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/type_float.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/setup.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_common.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/scalar_constants.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/quaternion_geometric.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/../geometric.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/../exponential.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/../ext/vector_relational.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/quaternion_geometric.inl \
  dependencies/include/glm/gtc/../gtc/../ext/../trigonometric.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../exponential.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_common.inl \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_float.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/type_quat.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../detail/type_mat3x3.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../detail/type_mat4x4.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../detail/type_vec3.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../detail/type_vec4.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/vector_relational.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/quaternion_relational.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/../vector_relational.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/quaternion_relational.inl \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../gtc/constants.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../gtc/matrix_transform.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/type_quat.inl \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../trigonometric.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../exponential.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/quaternion_common.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/quaternion_geometric.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_float_precision.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_double.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_double_precision.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_relational.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_geometric.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_trigonometric.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/scalar_constants.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_trigonometric.inl \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_transform.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../geometric.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/quaternion_transform.inl \
  dependencies/include/glm/gtc/../gtc/../detail/type_mat3x3.hpp \
  dependencies/include/glm/gtc/../gtc/../detail/type_mat4x4.hpp \
  dependencies/include/glm/gtc/../gtc/../detail/type_vec3.hpp \
  dependencies/include/glm/gtc/../gtc/../detail/type_vec4.hpp \
  dependencies/include/glm/gtc/../gtc/quaternion.inl \
  dependencies/include/glm/gtc/../gtc/../trigonometric.hpp \
  dependencies/include/glm/gtc/../gtc/../geometric.hpp \
  dependencies/include/glm/gtc/../gtc/../exponential.hpp \
  dependencies/include/glm/gtc/../gtc/epsilon.hpp \
  dependencies/include/glm/gtc/../gtc/../detail/setup.hpp \
  dependencies/include/glm/gtc/../gtc/../detail/qualifier.hpp \
  dependencies/include/glm/gtc/../gtc/epsilon.inl \
  dependencies/include/glm/gtc/../gtc/../vector_relational.hpp \
  dependencies/include/glm/gtc/../gtc/../common.hpp \
  dependencies/include/glm/gtc/../gtc/vec1.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_bool1.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../detail/type_vec1.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_bool1_precision.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_float1.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_float1_precision.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_double1.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_double1_precision.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_int1.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_int1_sized.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/vector_int1.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/scalar_int_sized.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_uint1.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/vector_uint1_sized.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/vector_uint1.hpp \
  dependencies/include/glm/gtc/../gtc/../ext/../ext/scalar_uint_sized.hpp \
  dependencies/include/glm/gtc/../mat2x2.hpp \
  dependencies/include/glm/gtc/../mat2x3.hpp \
  dependencies/include/glm/gtc/../mat2x4.hpp \
  dependencies/include/glm/gtc/../mat3x2.hpp \
  dependencies/include/glm/gtc/../mat3x3.hpp \
  dependencies/include/glm/gtc/../mat3x4.hpp \
  dependencies/include/glm/gtc/../mat4x2.hpp \
  dependencies/include/glm/gtc/../mat4x3.hpp \
  dependencies/include/glm/gtc/type_ptr.inl \
  dependencies/include/stb_image/stb_image.h \
  dependencies/include/my_libraries/mesh.h \
  dependencies/include/my_libraries/model.h \
  dependencies/include/my_libraries/circle.h \
  dependencies/include/my_libraries/triangle.h \
  dependencies/include/my_libraries/arrow.h \
  dependencies/include/shader/shader.h \
  dependencies/include/my_libraries/sphere.h \
  dependencies/include/my_libraries/points.h \
  dependencies/include/camera/camera.h \
  dependencies/include/libsgp4/SGP4.h dependencies/include/libsgp4/Tle.h \
  dependencies/include/libsgp4/Util.h \
  dependencies/include/libsgp4/Globals.h \
  dependencies/include/libsgp4/DateTime.h \
  dependencies/include/libsgp4/TimeSpan.h \
  dependencies/include/libsgp4/TleException.h \
  dependencies/include/libsgp4/OrbitalElements.h \
  dependencies/include/libsgp4/Eci.h \
  dependencies/include/libsgp4/CoordGeodetic.h \
  dependencies/include/libsgp4/Vector.h \
  dependencies/include/libsgp4/SatelliteException.h \
  dependencies/include/libsgp4/DecayedException.h \
  dependencies/include/libsgp4/CoordTopocentric.h \
  dependencies/include/libsgp4/Observer.h \
  dependencies/include/my_libraries/line.h \
  dependencies/include/my_libraries/Earth.h \
  dependencies/include/libsgp4/SolarPosition.h \
  dependencies/include/my_libraries/TSqueue.h \
  /usr/local/include/curlpp/cURLpp.hpp \
  /usr/local/include/curlpp/Easy.hpp \
  /usr/local/include/curlpp/internal/CurlHandle.hpp \
  /usr/local/include/curlpp/internal/../Exception.hpp \
  /usr/local/include/curlpp/internal/../Types.hpp \
  /usr/local/include/curlpp/internal/CurlHandle.inl \
  /usr/local/include/curlpp/internal/OptionList.hpp \
  /usr/local/include/curlpp/internal/../OptionBase.hpp \
  /usr/local/include/curlpp/Option.hpp \
  /usr/local/include/curlpp/internal/OptionContainer.hpp \
  /usr/local/include/curlpp/internal/OptionContainerType.hpp \
  /usr/local/include/curlpp/internal/SList.hpp \
  /usr/local/include/curlpp/internal/../Form.hpp \
  /usr/local/include/utilspp/clone_ptr.hpp \
  /usr/local/include/curlpp/internal/OptionContainer.inl \
  /usr/local/include/curlpp/OptionBase.hpp \
  /usr/local/include/curlpp/Option.inl \
  /usr/local/include/curlpp/internal/OptionSetter.hpp \
  /usr/local/include/curlpp/internal/OptionSetter.inl \
  /usr/local/include/curlpp/Exception.hpp \
  /usr/local/include/curlpp/Easy.inl \
  /usr/local/include/curlpp/Options.hpp \
  dependencies/include/nlohmann/json.hpp
dependencies/include/imgui/imgui.h:
dependencies/include/imgui/imconfig.h:
dependencies/include/imgui/backends/imgui_impl_glfw.h:
dependencies/include/imgui/backends/imgui_impl_opengl3.h:
dependencies/include/glad/glad.h:
dependencies/include/KHR/khrplatform.h:
dependencies/include/GLFW/glfw3.h:
dependencies/include/Eigen/Core:
dependencies/include/Eigen/src/Core/util/DisableStupidWarnings.h:
dependencies/include/Eigen/src/Core/util/Macros.h:
dependencies/include/Eigen/src/Core/util/ConfigureVectorization.h:
dependencies/include/Eigen/src/Core/util/MKL_support.h:
dependencies/include/Eigen/src/Core/util/Constants.h:
dependencies/include/Eigen/src/Core/util/Meta.h:
dependencies/include/Eigen/src/Core/util/ForwardDeclarations.h:
dependencies/include/Eigen/src/Core/util/StaticAssert.h:
dependencies/include/Eigen/src/Core/util/XprHelper.h:
dependencies/include/Eigen/src/Core/util/Memory.h:
dependencies/include/Eigen/src/Core/util/IntegralConstant.h:
dependencies/include/Eigen/src/Core/util/SymbolicIndex.h:
dependencies/include/Eigen/src/Core/NumTraits.h:
dependencies/include/Eigen/src/Core/MathFunctions.h:
dependencies/include/Eigen/src/Core/GenericPacketMath.h:
dependencies/include/Eigen/src/Core/MathFunctionsImpl.h:
dependencies/include/Eigen/src/Core/arch/Default/ConjHelper.h:
dependencies/include/Eigen/src/Core/arch/Default/Half.h:
dependencies/include/Eigen/src/Core/arch/Default/BFloat16.h:
dependencies/include/Eigen/src/Core/arch/Default/TypeCasting.h:
dependencies/include/Eigen/src/Core/arch/Default/GenericPacketMathFunctionsFwd.h:
dependencies/include/Eigen/src/Core/arch/SSE/PacketMath.h:
dependencies/include/Eigen/src/Core/arch/SSE/TypeCasting.h:
dependencies/include/Eigen/src/Core/arch/SSE/MathFunctions.h:
dependencies/include/Eigen/src/Core/arch/SSE/Complex.h:
dependencies/include/Eigen/src/Core/arch/Default/Settings.h:
dependencies/include/Eigen/src/Core/arch/Default/GenericPacketMathFunctions.h:
dependencies/include/Eigen/src/Core/functors/TernaryFunctors.h:
dependencies/include/Eigen/src/Core/functors/BinaryFunctors.h:
dependencies/include/Eigen/src/Core/functors/UnaryFunctors.h:
dependencies/include/Eigen/src/Core/functors/NullaryFunctors.h:
dependencies/include/Eigen/src/Core/functors/StlFunctors.h:
dependencies/include/Eigen/src/Core/functors/AssignmentFunctors.h:
dependencies/include/Eigen/src/Core/util/IndexedViewHelper.h:
dependencies/include/Eigen/src/Core/util/ReshapedHelper.h:
dependencies/include/Eigen/src/Core/ArithmeticSequence.h:
dependencies/include/Eigen/src/Core/IO.h:
dependencies/include/Eigen/src/Core/DenseCoeffsBase.h:
dependencies/include/Eigen/src/Core/DenseBase.h:
dependencies/include/Eigen/src/Core/../plugins/CommonCwiseUnaryOps.h:
dependencies/include/Eigen/src/Core/../plugins/BlockMethods.h:
dependencies/include/Eigen/src/Core/../plugins/IndexedViewMethods.h:
dependencies/include/Eigen/src/Core/../plugins/ReshapedMethods.h:
dependencies/include/Eigen/src/Core/MatrixBase.h:
dependencies/include/Eigen/src/Core/../plugins/CommonCwiseBinaryOps.h:
dependencies/include/Eigen/src/Core/../plugins/MatrixCwiseUnaryOps.h:
dependencies/include/Eigen/src/Core/../plugins/MatrixCwiseBinaryOps.h:
dependencies/include/Eigen/src/Core/EigenBase.h:
dependencies/include/Eigen/src/Core/Product.h:
dependencies/include/Eigen/src/Core/CoreEvaluators.h:
dependencies/include/Eigen/src/Core/AssignEvaluator.h:
dependencies/include/Eigen/src/Core/Assign.h:
dependencies/include/Eigen/src/Core/ArrayBase.h:
dependencies/include/Eigen/src/Core/../plugins/ArrayCwiseUnaryOps.h:
dependencies/include/Eigen/src/Core/../plugins/ArrayCwiseBinaryOps.h:
dependencies/include/Eigen/src/Core/util/BlasUtil.h:
dependencies/include/Eigen/src/Core/DenseStorage.h:
dependencies/include/Eigen/src/Core/NestByValue.h:
dependencies/include/Eigen/src/Core/ReturnByValue.h:
dependencies/include/Eigen/src/Core/NoAlias.h:
dependencies/include/Eigen/src/Core/PlainObjectBase.h:
dependencies/include/Eigen/src/Core/Matrix.h:
dependencies/include/Eigen/src/Core/Array.h:
dependencies/include/Eigen/src/Core/CwiseTernaryOp.h:
dependencies/include/Eigen/src/Core/CwiseBinaryOp.h:
dependencies/include/Eigen/src/Core/CwiseUnaryOp.h:
dependencies/include/Eigen/src/Core/CwiseNullaryOp.h:
dependencies/include/Eigen/src/Core/CwiseUnaryView.h:
dependencies/include/Eigen/src/Core/SelfCwiseBinaryOp.h:
dependencies/include/Eigen/src/Core/Dot.h:
dependencies/include/Eigen/src/Core/StableNorm.h:
dependencies/include/Eigen/src/Core/Stride.h:
dependencies/include/Eigen/src/Core/MapBase.h:
dependencies/include/Eigen/src/Core/Map.h:
dependencies/include/Eigen/src/Core/Ref.h:
dependencies/include/Eigen/src/Core/Block.h:
dependencies/include/Eigen/src/Core/VectorBlock.h:
dependencies/include/Eigen/src/Core/IndexedView.h:
dependencies/include/Eigen/src/Core/Reshaped.h:
dependencies/include/Eigen/src/Core/Transpose.h:
dependencies/include/Eigen/src/Core/DiagonalMatrix.h:
dependencies/include/Eigen/src/Core/Diagonal.h:
dependencies/include/Eigen/src/Core/DiagonalProduct.h:
dependencies/include/Eigen/src/Core/Redux.h:
dependencies/include/Eigen/src/Core/Visitor.h:
dependencies/include/Eigen/src/Core/Fuzzy.h:
dependencies/include/Eigen/src/Core/Swap.h:
dependencies/include/Eigen/src/Core/CommaInitializer.h:
dependencies/include/Eigen/src/Core/GeneralProduct.h:
dependencies/include/Eigen/src/Core/Solve.h:
dependencies/include/Eigen/src/Core/Inverse.h:
dependencies/include/Eigen/src/Core/SolverBase.h:
dependencies/include/Eigen/src/Core/PermutationMatrix.h:
dependencies/include/Eigen/src/Core/Transpositions.h:
dependencies/include/Eigen/src/Core/TriangularMatrix.h:
dependencies/include/Eigen/src/Core/SelfAdjointView.h:
dependencies/include/Eigen/src/Core/products/GeneralBlockPanelKernel.h:
dependencies/include/Eigen/src/Core/products/Parallelizer.h:
dependencies/include/Eigen/src/Core/ProductEvaluators.h:
dependencies/include/Eigen/src/Core/products/GeneralMatrixVector.h:
dependencies/include/Eigen/src/Core/products/GeneralMatrixMatrix.h:
dependencies/include/Eigen/src/Core/SolveTriangular.h:
dependencies/include/Eigen/src/Core/products/GeneralMatrixMatrixTriangular.h:
dependencies/include/Eigen/src/Core/products/SelfadjointMatrixVector.h:
dependencies/include/Eigen/src/Core/products/SelfadjointMatrixMatrix.h:
dependencies/include/Eigen/src/Core/products/SelfadjointProduct.h:
dependencies/include/Eigen/src/Core/products/SelfadjointRank2Update.h:
dependencies/include/Eigen/src/Core/products/TriangularMatrixVector.h:
dependencies/include/Eigen/src/Core/products/TriangularMatrixMatrix.h:
dependencies/include/Eigen/src/Core/products/TriangularSolverMatrix.h:
dependencies/include/Eigen/src/Core/products/TriangularSolverVector.h:
dependencies/include/Eigen/src/Core/BandMatrix.h:
dependencies/include/Eigen/src/Core/CoreIterators.h:
dependencies/include/Eigen/src/Core/ConditionEstimator.h:
dependencies/include/Eigen/src/Core/BooleanRedux.h:
dependencies/include/Eigen/src/Core/Select.h:
dependencies/include/Eigen/src/Core/VectorwiseOp.h:
dependencies/include/Eigen/src/Core/PartialReduxEvaluator.h:
dependencies/include/Eigen/src/Core/Random.h:
dependencies/include/Eigen/src/Core/Replicate.h:
dependencies/include/Eigen/src/Core/Reverse.h:
dependencies/include/Eigen/src/Core/ArrayWrapper.h:
dependencies/include/Eigen/src/Core/StlIterators.h:
dependencies/include/Eigen/src/Core/GlobalFunctions.h:
dependencies/include/Eigen/src/Core/util/ReenableStupidWarnings.h:
dependencies/include/glm/glm.hpp:
dependencies/include/glm/detail/_fixes.hpp:
dependencies/include/glm/detail/setup.hpp:
dependencies/include/glm/detail/../simd/platform.h:
dependencies/include/glm/fwd.hpp:
dependencies/include/glm/detail/qualifier.hpp:
dependencies/include/glm/vec2.hpp:
dependencies/include/glm/./ext/vector_bool2.hpp:
dependencies/include/glm/./ext/../detail/type_vec2.hpp:
dependencies/include/glm/./ext/../detail/qualifier.hpp:
dependencies/include/glm/./ext/../detail/type_vec2.inl:
dependencies/include/glm/./ext/../detail/./compute_vector_relational.hpp:
dependencies/include/glm/./ext/../detail/./setup.hpp:
dependencies/include/glm/./ext/vector_bool2_precision.hpp:
dependencies/include/glm/./ext/vector_float2.hpp:
dependencies/include/glm/./ext/vector_float2_precision.hpp:
dependencies/include/glm/./ext/vector_double2.hpp:
dependencies/include/glm/./ext/vector_double2_precision.hpp:
dependencies/include/glm/./ext/vector_int2.hpp:
dependencies/include/glm/./ext/vector_int2_sized.hpp:
dependencies/include/glm/./ext/../ext/vector_int2.hpp:
dependencies/include/glm/./ext/../ext/scalar_int_sized.hpp:
dependencies/include/glm/./ext/../ext/../detail/setup.hpp:
dependencies/include/glm/./ext/vector_uint2.hpp:
dependencies/include/glm/./ext/vector_uint2_sized.hpp:
dependencies/include/glm/./ext/../ext/vector_uint2.hpp:
dependencies/include/glm/./ext/../ext/scalar_uint_sized.hpp:
dependencies/include/glm/vec3.hpp:
dependencies/include/glm/./ext/vector_bool3.hpp:
dependencies/include/glm/./ext/../detail/type_vec3.hpp:
dependencies/include/glm/./ext/../detail/type_vec3.inl:
dependencies/include/glm/./ext/../detail/compute_vector_relational.hpp:
dependencies/include/glm/./ext/vector_bool3_precision.hpp:
dependencies/include/glm/./ext/vector_float3.hpp:
dependencies/include/glm/./ext/vector_float3_precision.hpp:
dependencies/include/glm/./ext/vector_double3.hpp:
dependencies/include/glm/./ext/vector_double3_precision.hpp:
dependencies/include/glm/./ext/vector_int3.hpp:
dependencies/include/glm/./ext/vector_int3_sized.hpp:
dependencies/include/glm/./ext/../ext/vector_int3.hpp:
dependencies/include/glm/./ext/vector_uint3.hpp:
dependencies/include/glm/./ext/vector_uint3_sized.hpp:
dependencies/include/glm/./ext/../ext/vector_uint3.hpp:
dependencies/include/glm/vec4.hpp:
dependencies/include/glm/./ext/vector_bool4.hpp:
dependencies/include/glm/./ext/../detail/type_vec4.hpp:
dependencies/include/glm/./ext/../detail/type_vec4.inl:
dependencies/include/glm/./ext/vector_bool4_precision.hpp:
dependencies/include/glm/./ext/vector_float4.hpp:
dependencies/include/glm/./ext/vector_float4_precision.hpp:
dependencies/include/glm/./ext/vector_double4.hpp:
dependencies/include/glm/./ext/vector_double4_precision.hpp:
dependencies/include/glm/./ext/../detail/setup.hpp:
dependencies/include/glm/./ext/vector_int4.hpp:
dependencies/include/glm/./ext/vector_int4_sized.hpp:
dependencies/include/glm/./ext/../ext/vector_int4.hpp:
dependencies/include/glm/./ext/vector_uint4.hpp:
dependencies/include/glm/./ext/vector_uint4_sized.hpp:
dependencies/include/glm/./ext/../ext/vector_uint4.hpp:
dependencies/include/glm/mat2x2.hpp:
dependencies/include/glm/./ext/matrix_double2x2.hpp:
dependencies/include/glm/./ext/../detail/type_mat2x2.hpp:
dependencies/include/glm/./ext/../detail/type_mat2x2.inl:
dependencies/include/glm/./ext/../detail/../matrix.hpp:
dependencies/include/glm/./ext/../detail/../detail/qualifier.hpp:
dependencies/include/glm/./ext/../detail/../detail/setup.hpp:
dependencies/include/glm/./ext/../detail/../vec2.hpp:
dependencies/include/glm/./ext/../detail/../vec3.hpp:
dependencies/include/glm/./ext/../detail/../vec4.hpp:
dependencies/include/glm/./ext/../detail/../mat2x2.hpp:
dependencies/include/glm/./ext/../detail/../mat2x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double2x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_vec2.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_vec3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x3.inl:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double2x3_precision.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float2x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float2x3_precision.hpp:
dependencies/include/glm/./ext/../detail/../mat2x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double2x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_vec4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x4.inl:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double2x4_precision.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float2x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float2x4_precision.hpp:
dependencies/include/glm/./ext/../detail/../mat3x2.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x2.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x2.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x2.inl:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x2_precision.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x2.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x2_precision.hpp:
dependencies/include/glm/./ext/../detail/../mat3x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x3.inl:
dependencies/include/glm/./ext/../detail/.././ext/../detail/../matrix.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x3_precision.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x3_precision.hpp:
dependencies/include/glm/./ext/../detail/../mat3x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat3x4.inl:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double3x4_precision.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float3x4_precision.hpp:
dependencies/include/glm/./ext/../detail/../mat4x2.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x2.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x2.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x2.inl:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x2_precision.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x2.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x2_precision.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat2x2.hpp:
dependencies/include/glm/./ext/../detail/../mat4x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x3.inl:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x3_precision.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x3.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x3_precision.hpp:
dependencies/include/glm/./ext/../detail/../mat4x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/../detail/type_mat4x4.inl:
dependencies/include/glm/./ext/../detail/.././ext/matrix_double4x4_precision.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x4.hpp:
dependencies/include/glm/./ext/../detail/.././ext/matrix_float4x4_precision.hpp:
dependencies/include/glm/./ext/../detail/../detail/func_matrix.inl:
dependencies/include/glm/./ext/../detail/../detail/../geometric.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/type_vec3.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/func_geometric.inl:
dependencies/include/glm/./ext/../detail/../detail/../detail/../exponential.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec1.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/qualifier.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec1.inl:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/./compute_vector_relational.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec2.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec3.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/type_vec4.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/func_exponential.inl:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/../vector_relational.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/../detail/qualifier.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/../detail/setup.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/../detail/func_vector_relational.inl:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/_vectorize.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../common.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/_fixes.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/func_common.inl:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/compute_common.hpp:
dependencies/include/glm/./ext/../detail/../detail/../detail/../detail/setup.hpp:
dependencies/include/glm/./ext/matrix_double2x2_precision.hpp:
dependencies/include/glm/./ext/matrix_float2x2.hpp:
dependencies/include/glm/./ext/matrix_float2x2_precision.hpp:
dependencies/include/glm/mat2x3.hpp:
dependencies/include/glm/mat2x4.hpp:
dependencies/include/glm/mat3x2.hpp:
dependencies/include/glm/mat3x3.hpp:
dependencies/include/glm/mat3x4.hpp:
dependencies/include/glm/mat4x2.hpp:
dependencies/include/glm/mat4x3.hpp:
dependencies/include/glm/mat4x4.hpp:
dependencies/include/glm/trigonometric.hpp:
dependencies/include/glm/detail/func_trigonometric.inl:
dependencies/include/glm/detail/_vectorize.hpp:
dependencies/include/glm/exponential.hpp:
dependencies/include/glm/common.hpp:
dependencies/include/glm/packing.hpp:
dependencies/include/glm/detail/func_packing.inl:
dependencies/include/glm/detail/../common.hpp:
dependencies/include/glm/detail/type_half.hpp:
dependencies/include/glm/detail/type_half.inl:
dependencies/include/glm/geometric.hpp:
dependencies/include/glm/matrix.hpp:
dependencies/include/glm/vector_relational.hpp:
dependencies/include/glm/integer.hpp:
dependencies/include/glm/detail/func_integer.inl:
dependencies/include/glm/gtc/matrix_transform.hpp:
dependencies/include/glm/gtc/../mat4x4.hpp:
dependencies/include/glm/gtc/../vec2.hpp:
dependencies/include/glm/gtc/../vec3.hpp:
dependencies/include/glm/gtc/../vec4.hpp:
dependencies/include/glm/gtc/../ext/matrix_projection.hpp:
dependencies/include/glm/gtc/../ext/../gtc/constants.hpp:
dependencies/include/glm/gtc/../ext/../gtc/../ext/scalar_constants.hpp:
dependencies/include/glm/gtc/../ext/../gtc/../ext/../detail/setup.hpp:
dependencies/include/glm/gtc/../ext/../gtc/../ext/scalar_constants.inl:
dependencies/include/glm/gtc/../ext/../gtc/constants.inl:
dependencies/include/glm/gtc/../ext/../geometric.hpp:
dependencies/include/glm/gtc/../ext/../trigonometric.hpp:
dependencies/include/glm/gtc/../ext/../matrix.hpp:
dependencies/include/glm/gtc/../ext/matrix_projection.inl:
dependencies/include/glm/gtc/../ext/matrix_clip_space.hpp:
dependencies/include/glm/gtc/../ext/../ext/scalar_constants.hpp:
dependencies/include/glm/gtc/../ext/matrix_clip_space.inl:
dependencies/include/glm/gtc/../ext/matrix_transform.hpp:
dependencies/include/glm/gtc/../ext/matrix_transform.inl:
dependencies/include/glm/gtc/matrix_transform.inl:
dependencies/include/glm/gtc/../geometric.hpp:
dependencies/include/glm/gtc/../trigonometric.hpp:
dependencies/include/glm/gtc/../matrix.hpp:
dependencies/include/glm/gtc/type_ptr.hpp:
dependencies/include/glm/gtc/../gtc/quaternion.hpp:
dependencies/include/glm/gtc/../gtc/../gtc/constants.hpp:
dependencies/include/glm/gtc/../gtc/../gtc/matrix_transform.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_relational.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/qualifier.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_relational.inl:
dependencies/include/glm/gtc/../gtc/../ext/../vector_relational.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../common.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/type_float.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/setup.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_common.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/scalar_constants.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/quaternion_geometric.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/../geometric.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/../exponential.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/../ext/vector_relational.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/quaternion_geometric.inl:
dependencies/include/glm/gtc/../gtc/../ext/../trigonometric.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../exponential.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_common.inl:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_float.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/type_quat.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../detail/type_mat3x3.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../detail/type_mat4x4.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../detail/type_vec3.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../detail/type_vec4.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/vector_relational.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/quaternion_relational.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/../vector_relational.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/quaternion_relational.inl:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../gtc/constants.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../gtc/matrix_transform.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/type_quat.inl:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../trigonometric.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../exponential.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/quaternion_common.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/../ext/quaternion_geometric.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_float_precision.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_double.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_double_precision.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_relational.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_geometric.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_trigonometric.hpp:
dependencies/include/glm/gtc/../gtc/../ext/scalar_constants.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_trigonometric.inl:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_transform.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../geometric.hpp:
dependencies/include/glm/gtc/../gtc/../ext/quaternion_transform.inl:
dependencies/include/glm/gtc/../gtc/../detail/type_mat3x3.hpp:
dependencies/include/glm/gtc/../gtc/../detail/type_mat4x4.hpp:
dependencies/include/glm/gtc/../gtc/../detail/type_vec3.hpp:
dependencies/include/glm/gtc/../gtc/../detail/type_vec4.hpp:
dependencies/include/glm/gtc/../gtc/quaternion.inl:
dependencies/include/glm/gtc/../gtc/../trigonometric.hpp:
dependencies/include/glm/gtc/../gtc/../geometric.hpp:
dependencies/include/glm/gtc/../gtc/../exponential.hpp:
dependencies/include/glm/gtc/../gtc/epsilon.hpp:
dependencies/include/glm/gtc/../gtc/../detail/setup.hpp:
dependencies/include/glm/gtc/../gtc/../detail/qualifier.hpp:
dependencies/include/glm/gtc/../gtc/epsilon.inl:
dependencies/include/glm/gtc/../gtc/../vector_relational.hpp:
dependencies/include/glm/gtc/../gtc/../common.hpp:
dependencies/include/glm/gtc/../gtc/vec1.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_bool1.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../detail/type_vec1.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_bool1_precision.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_float1.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_float1_precision.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_double1.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_double1_precision.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_int1.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_int1_sized.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/vector_int1.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/scalar_int_sized.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_uint1.hpp:
dependencies/include/glm/gtc/../gtc/../ext/vector_uint1_sized.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/vector_uint1.hpp:
dependencies/include/glm/gtc/../gtc/../ext/../ext/scalar_uint_sized.hpp:
dependencies/include/glm/gtc/../mat2x2.hpp:
dependencies/include/glm/gtc/../mat2x3.hpp:
dependencies/include/glm/gtc/../mat2x4.hpp:
dependencies/include/glm/gtc/../mat3x2.hpp:
dependencies/include/glm/gtc/../mat3x3.hpp:
dependencies/include/glm/gtc/../mat3x4.hpp:
dependencies/include/glm/gtc/../mat4x2.hpp:
dependencies/include/glm/gtc/../mat4x3.hpp:
dependencies/include/glm/gtc/type_ptr.inl:
dependencies/include/stb_image/stb_image.h:
dependencies/include/my_libraries/mesh.h:
dependencies/include/my_libraries/model.h:
dependencies/include/my_libraries/circle.h:
dependencies/include/my_libraries/triangle.h:
dependencies/include/my_libraries/arrow.h:
dependencies/include/shader/shader.h:
dependencies/include/my_libraries/sphere.h:
dependencies/include/my_libraries/points.h:
dependencies/include/camera/camera.h:
dependencies/include/libsgp4/SGP4.h:
dependencies/include/libsgp4/Tle.h:
dependencies/include/libsgp4/Util.h:
dependencies/include/libsgp4/Globals.h:
dependencies/include/libsgp4/DateTime.h:
dependencies/include/libsgp4/TimeSpan.h:
dependencies/include/libsgp4/TleException.h:
dependencies/include/libsgp4/OrbitalElements.h:
dependencies/include/libsgp4/Eci.h:
dependencies/include/libsgp4/CoordGeodetic.h:
dependencies/include/libsgp4/Vector.h:
dependencies/include/libsgp4/SatelliteException.h:
dependencies/include/libsgp4/DecayedException.h:
dependencies/include/libsgp4/CoordTopocentric.h:
dependencies/include/libsgp4/Observer.h:
dependencies/include/my_libraries/line.h:
dependencies/include/my_libraries/Earth.h:
dependencies/include/libsgp4/SolarPosition.h:
dependencies/include/my_libraries/TSqueue.h:
/usr/local/include/curlpp/cURLpp.hpp:
/usr/local/include/curlpp/Easy.hpp:
/usr/local/include/curlpp/internal/CurlHandle.hpp:
/usr/local/include/curlpp/internal/../Exception.hpp:
/usr/local/include/curlpp/internal/../Types.hpp:
/usr/local/include/curlpp/internal/CurlHandle.inl:
/usr/local/include/curlpp/internal/OptionList.hpp:
/usr/local/include/curlpp/internal/../OptionBase.hpp:
/usr/local/include/curlpp/Option.hpp:
/usr/local/include/curlpp/internal/OptionContainer.hpp:
/usr/local/include/curlpp/internal/OptionContainerType.hpp:
/usr/local/include/curlpp/internal/SList.hpp:
/usr/local/include/curlpp/internal/../Form.hpp:
/usr/local/include/utilspp/clone_ptr.hpp:
/usr/local/include/curlpp/internal/OptionContainer.inl:
/usr/local/include/curlpp/OptionBase.hpp:
/usr/local/include/curlpp/Option.inl:
/usr/local/include/curlpp/internal/OptionSetter.hpp:
/usr/local/include/curlpp/internal/OptionSetter.inl:
/usr/local/include/curlpp/Exception.hpp:
/usr/local/include/curlpp/Easy.inl:
/usr/local/include/curlpp/Options.hpp:
dependencies/include/nlohmann/json.hpp:
