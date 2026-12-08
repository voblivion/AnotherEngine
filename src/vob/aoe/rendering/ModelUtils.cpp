#include <vob/aoe/rendering/ModelUtils.h>

#include <vob/aoe/rendering/BufferUtils.h>
#include <vob/aoe/rendering/VertexArrayUtils.h>

#include <vob/misc/std/container_util.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>


namespace vob::aoegl
{
	namespace
	{
		template <typename T, typename = void, typename = void>
		struct has_rig_data : std::false_type {};

		template <typename T>
		struct has_rig_data<T, std::void_t<decltype(T::boneIndices)>, std::void_t<decltype(T::boneWeights)>> : std::true_type {};

		template <typename TMeshData>
		MeshCreateInfo makeMeshCreateInfo(TMeshData const& a_meshData)
		{
			using VertexType = std::remove_cvref_t<decltype(a_meshData.vertices.front())>;
			using IndexType = std::remove_cvref_t<decltype(a_meshData.indices.front())>;

			auto createInfo = MeshCreateInfo{};
			createInfo.vertexBuffer.size = static_cast<GLsizeiptr>(a_meshData.vertices.size() * sizeof(VertexType));
			createInfo.indexBuffer.size = static_cast<GLsizeiptr>(a_meshData.indices.size() * sizeof(IndexType));

			auto& vertexArray = createInfo.vertexArray;
			vertexArray.bindings.push_back({ .bindingIndex = 0, .offset = 0, .stride = sizeof(VertexType) });
			vertexArray.attributes.push_back({
				.location = k_vertexPositionLocation,
				.bindingIndex = 0,
				.componentCount = 3,
				.type = GL_FLOAT,
				.offset = offsetof(VertexType, position) });
			vertexArray.attributes.push_back({
				.location = k_vertexNormalLocation,
				.bindingIndex = 0,
				.componentCount = 3,
				.type = GL_FLOAT,
				.offset = offsetof(VertexType, normal) });
			vertexArray.attributes.push_back({
				.location = k_vertexUVLocation,
				.bindingIndex = 0,
				.componentCount = 2,
				.type = GL_FLOAT,
				.offset = offsetof(VertexType, uv) });
			vertexArray.attributes.push_back({
				.location = k_vertexTangentLocation,
				.bindingIndex = 0,
				.componentCount = 3,
				.type = GL_FLOAT,
				.offset = offsetof(VertexType, tangent) });

			if constexpr (has_rig_data<VertexType>::value)
			{
				vertexArray.attributes.push_back({
					.location = k_vertexBoneIndicesLocation,
					.bindingIndex = 0,
					.componentCount = 4,
					.type = GL_INT,
					.isInteger = true,
					.offset = offsetof(VertexType, boneIndices) });
				vertexArray.attributes.push_back({
					.location = k_vertexBoneWeightsLocation,
					.bindingIndex = 0,
					.componentCount = 4,
					.type = GL_FLOAT,
					.offset = offsetof(VertexType, boneWeights) });
			}

			return createInfo;
		}

		template <typename TMeshData>
		float computeMeshBoundingRadius(TMeshData const& a_meshData)
		{
			auto boundingRadius = 0.0f;
			for (auto const& vertex : a_meshData.vertices)
			{
				auto const vertexLengthSq = glm::dot(vertex.position, vertex.position);
				if (boundingRadius * boundingRadius < vertexLengthSq)
				{
					boundingRadius = std::sqrt(vertexLengthSq);
				}
			}

			return boundingRadius;
		}

		template <typename TMeshData>
		std::shared_ptr<GpuMesh> createMesh(
			GpuDeleteQueue& a_deleteQueue,
			MeshCreateInfo const& a_createInfo,
			TMeshData const& a_meshData,
			float& o_boundingRadius)
		{
			auto const vbo = createBuffer(a_createInfo.vertexBuffer, a_meshData.vertices.data());
			auto const ebo = createBuffer(a_createInfo.indexBuffer, a_meshData.indices.data());

			auto bindingBuffers = std::vector<GraphicId>(a_createInfo.vertexArray.bindings.size(), k_invalidId);
			bindingBuffers[0] = vbo;
			auto const vao = createVertexArray(a_createInfo.vertexArray, bindingBuffers, ebo);

			auto const mesh = std::make_shared<GpuMesh>(
				GpuVertexArray{ a_deleteQueue, vao },
				GpuBuffer{ a_deleteQueue, vbo },
				GpuBuffer{ a_deleteQueue, ebo },
				mistd::isize(a_meshData.indices));

			o_boundingRadius = std::max(o_boundingRadius, computeMeshBoundingRadius(a_meshData));

			return mesh;
		}

		template<typename TModelData, typename TMakeMeshCreateInfo>
		Model createModel(
			GpuDeleteQueue& a_deleteQueue,
			TModelData const& a_modelData,
			TMakeMeshCreateInfo const& a_makeMeshCreateInfo)
		{
			Model model;
			for (auto const& meshData : a_modelData.meshes)
			{
				model.meshes.push_back(
					createMesh(a_deleteQueue, a_makeMeshCreateInfo(meshData), meshData, model.boundingRadius));
			}

			return model;
		}
	}

	MeshCreateInfo makeStaticMeshCreateInfo(StaticMeshData const& a_staticMeshData)
	{
		return makeMeshCreateInfo(a_staticMeshData);
	}

	MeshCreateInfo makeRiggedMeshCreateInfo(RiggedMeshData const& a_riggedMeshData)
	{
		return makeMeshCreateInfo(a_riggedMeshData);
	}

	MeshCreateInfo makeInstancedMeshCreateInfo(StaticMeshData const& a_staticMeshData)
	{
		auto createInfo = makeMeshCreateInfo(a_staticMeshData);

		static constexpr auto k_perInstanceDivisor = 1;
		createInfo.vertexArray.bindings.push_back({ .bindingIndex = 1, .divisor = k_perInstanceDivisor });
		for (auto i = 0; i < 4; ++i)
		{
			createInfo.vertexArray.attributes.push_back({
				.location = static_cast<GraphicIndex>(k_instanceRow0Location + i),
				.bindingIndex = 1,
				.componentCount = 4,
				.type = GL_FLOAT,
				.offset = static_cast<GraphicIndex>(i * sizeof(glm::vec4)) });
		}

		return createInfo;
	}

	float computeStaticMeshBoundingRadius(StaticMeshData const& a_staticMeshData)
	{
		return computeMeshBoundingRadius(a_staticMeshData);
	}

	float computeRiggedMeshBoundingRadius(RiggedMeshData const& a_riggedMeshData)
	{
		return computeMeshBoundingRadius(a_riggedMeshData);
	}

	std::shared_ptr<GpuMesh> createStaticMesh(
		GpuDeleteQueue& a_deleteQueue, StaticMeshData const& a_staticMeshData, float& o_boundingRadius)
	{
		return createMesh(
			a_deleteQueue, makeStaticMeshCreateInfo(a_staticMeshData), a_staticMeshData, o_boundingRadius);
	}

	std::shared_ptr<GpuMesh> createRiggedMesh(
		GpuDeleteQueue& a_deleteQueue, RiggedMeshData const& a_riggedMeshData, float& o_boundingRadius)
	{
		return createMesh(
			a_deleteQueue, makeRiggedMeshCreateInfo(a_riggedMeshData), a_riggedMeshData, o_boundingRadius);
	}

	Model createStaticModel(GpuDeleteQueue& a_deleteQueue, StaticModelData const& a_staticModelData)
	{
		return createModel(a_deleteQueue, a_staticModelData, makeStaticMeshCreateInfo);
	}

	Model createRiggedModel(GpuDeleteQueue& a_deleteQueue, RiggedModelData const& a_riggedModelData)
	{
		return createModel(a_deleteQueue, a_riggedModelData, makeRiggedMeshCreateInfo);
	}

	Model createInstancedModel(GpuDeleteQueue& a_deleteQueue, StaticModelData const& a_staticModelData)
	{
		return createModel(a_deleteQueue, a_staticModelData, makeInstancedMeshCreateInfo);
	}
}
