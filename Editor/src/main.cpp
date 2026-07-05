#include <Meka/Meka.hpp>
// #include <Editor.hpp>


class test : public MK::Layer {
public:
	test() = default;

	virtual void OnAttach() {

		i32 workGroupCnt[3];
		glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_COUNT, 0, &workGroupCnt[0]);
		glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_COUNT, 1, &workGroupCnt[1]);
		glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_COUNT, 2, &workGroupCnt[2]);
		printf("max work groups per compute shader: [%d, %d, %d]\n", workGroupCnt[0], workGroupCnt[1], workGroupCnt[2]);

		i32 workGroupSize[3];
		glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_SIZE, 0, &workGroupSize[0]);
		glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_SIZE, 1, &workGroupSize[1]);
		glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_SIZE, 2, &workGroupSize[2]);
		printf("max work group sizes per compute shader: [%d, %d, %d]\n", workGroupSize[0], workGroupSize[1], workGroupSize[2]);

		i32 workGroupInvocations;
		glGetIntegerv(GL_MAX_COMPUTE_WORK_GROUP_INVOCATIONS, &workGroupInvocations);
		printf("max invocations per compute shader: %d\n", workGroupInvocations);


		MK::TextureSettings textureSettings = {};
		textureSettings.MIN_FILTER = MK::TextureMinFilter::NEAREST;
		textureSettings.MAG_FILTER = MK::TextureMagFilter::NEAREST;

		MK::TextureCreateConfig textureCreateConfig = {};
		textureCreateConfig.Format = MK::TextureFormat::RGBA32F;
		textureCreateConfig.Width = 64;
		textureCreateConfig.Height = 64;

		textureHandle = MK::AssetManager::makeTexture("test/texture0", textureCreateConfig, textureSettings);

		// Texture data
		constexpr u64 dataSrcSize = 64 * 64 * 4;
		i32 data_I[dataSrcSize];

		for (u64 i = 0; i < dataSrcSize; i += 4) {
			data_I[i + 0] = 1.0f;
			data_I[i + 1] = 0.0f;
			data_I[i + 2] = 0.0f;
			data_I[i + 3] = 1.0f;
		}

		constexpr u64 dataDestSize = dataSrcSize * (sizeof(i32) / sizeof(u8));
		u8 conv_U[dataDestSize];
		memcpy(conv_U, data_I, dataDestSize);
		
		std::vector<u8> data_U(dataDestSize);
		for (u64 i = 0; i < dataDestSize; i++) data_U[i] = conv_U[i];

		Ref<MK::Texture> texture = MK::AssetManager::getTexture(textureHandle);
		texture->SetPixelData(data_U);


		standardShaderHandle = MK::AssetManager::makeShader("test/shader0", {
			R"(
				#type vertex
				layout (location = 0) in vec2 aPos;
				layout (location = 1) in vec2 aUV;

				layout (location = 0) out vec2 UV;

				void main() {
					gl_Position = vec4(aPos, 0.0, 1.0);
					UV = aUV;
				}

				#type fragment
				layout (location = 0) in vec2 UV;
				layout (location = 0) out vec4 fragCol;

				uniform sampler2D u_texture;

				void main() {
					fragCol = vec4(texture(u_texture, UV).rgb, 1.0);
				}
			)"
		});
		
		f32 verts[] = {
			 0.5, -0.5,		0.0, 1.0,
			-0.5, -0.5,		1.0, 1.0,
			-0.5,  0.5,		1.0, 0.0,
			 0.5,  0.5,		0.0, 0.0,
		};
		u32 indices[] = {
			0, 1, 2,
			2, 3, 0
		};
		
		vao.bind();
		vbo.bind();
		vbo.setData(verts, sizeof(verts));
		vbo.setLayout({ MK::AttribType::FLOAT2, MK::AttribType::FLOAT2 });
		ibo.bind();
		ibo.setData(indices, sizeof(indices));
		vao.unbind();


		compShaderHandle = MK::AssetManager::makeShader("test/shader1", {
			R"(
				#type compute

				layout (local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
				layout(rgba32f, binding = 0) uniform image2D u_texture;

				void main() {
					imageStore(u_texture, ivec2(gl_GlobalInvocationID.xy), vec4(0.0, 1.0, 0.0, 1.0));
				}
			)"
		});

	}
	virtual void OnEvent(MK::Event& e) {
		MK::EventDispatcher d(e);
		d.dispatch<MK::WindowCloseEvent>([&](MK::WindowCloseEvent& e) -> bool {
			MK::Application::Terminate();
			return true;
		});
	}
	virtual void OnUpdate(f32 dt) {

		glClear(GL_COLOR_BUFFER_BIT);
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

		Ref<MK::Texture> texture = MK::AssetManager::getTexture(textureHandle);

		Ref<MK::Shader> compShader = MK::AssetManager::getShader(compShaderHandle);
		compShader->bind();
		compShader->setImage("u_texture", texture->getID(), 0, GL_WRITE_ONLY, GL_RGBA32F);
		compShader->dispatch(64, 64, 1);
		compShader->barrier();

		Ref<MK::Shader> standardShader = MK::AssetManager::getShader(standardShaderHandle);
		standardShader->bind();
		standardShader->SetTexture("u_texture", texture->getID(), 0);

		vao.bind();
		vbo.bind();
		ibo.bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void*)0);
		vao.unbind();
	}

private:

	MK::AssetHandle textureHandle = {};

	MK::AssetHandle standardShaderHandle = {};
	MK::AssetHandle compShaderHandle = {};

	MK::VertexArray vao;
	MK::VertexBuffer vbo;
	MK::IndexBuffer ibo;

};


i32 main(i32 argc, char** argv) {

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	ASSERT((argc >= 2), "Expected project path!!!");
	ASSERT((std::filesystem::exists(path(argv[1]) / ".meka")), "Expected the first arguement to a valid project directory!!!");
	// TODO: Finish the whole project thingy and add serialization and stuff.

	MK::AppSpec spec = {};
	spec.Title = "Editor";
	spec.Width = 640;
	spec.Height = 640;
	spec.ProjectPath = path(argv[1]).lexically_normal();

	MK::Application::Init(spec);
	MK::Application::pushLayer(MakeRef<test>());
	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}