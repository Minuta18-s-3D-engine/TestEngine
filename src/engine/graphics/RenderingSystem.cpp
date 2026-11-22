#include "RenderingSystem.hpp"

RenderingSystem::RenderingSystem(
    ResourceManager& resourceManager_,
    GameObjectManager& gameObjectManager_,
    EventManager& eventManager_,
    Window& window_,
    MaterialDataBuffer& globalMaterialBuffer_
): resourceManager(&resourceManager_), gameObjectManager(gameObjectManager_),
    window(window_), eventManager(eventManager_),
    globalMaterialBuffer(globalMaterialBuffer_) {
    renderer = new ClusteredRenderer(window, *resourceManager);
    gBuffer = new GBuffer(window.getWidth(), window.getHeight());

    eventManager.subscribe<WindowResizeEvent>(
        this, &RenderingSystem::onWindowResize);

    lightingShaderHandle = resourceManager->getByPath<Shader>(
        "core://assets/shaders/light.engshader"
    );
}

RenderingSystem::~RenderingSystem() {
    delete gBuffer;
    delete renderer;
}

void RenderingSystem::onWindowResize(WindowResizeEvent& event) {
    gBuffer->resize(event.newWidth, event.newHeight);
}

void RenderingSystem::setDrawMode(uint newDrawMode) {
    this->drawMode = newDrawMode;
}

void RenderingSystem::bindCamera(Camera* camera) {
    this->camera = camera;
}
void RenderingSystem::renderQuad() {
    if (quadVAO == 0) {
        float quadVertices[] = {
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
             1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
             1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        };
        glGenVertexArrays(1, &quadVAO);
        glGenBuffers(1, &quadVBO);
        glBindVertexArray(quadVAO);
        glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    }
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}

void RenderingSystem::updateCache() {
    lightCache = gameObjectManager.getObjectsWithComponents
        <Transform, Behavior, PointLight>();
    objectsCache = gameObjectManager.getObjectsWithComponents
        <Transform, ModelComponent, Behavior>();
}

void RenderingSystem::render(float deltaTime) {
    time += deltaTime;
    currentFrame++;

    // camera is not bound, its possible to place here some effect in future
    if (camera == nullptr) {
        return;
    }
    
    renderer->updateLightData(lightCache);
    renderer->updateClusters(camera);
    
    Shader& lightingShader = resourceManager->require(lightingShaderHandle);
    gBuffer->bind();
    
    glm::mat4 proj = glm::mat4(1.0f);
    proj = glm::perspective(
        camera->getZoom(), 
        (float) window.getWidth() / (float) window.getHeight(), 
        camera->zNear, camera->zFar
    );
    glm::mat4 viewMat = camera->getViewMat();
    glm::mat4 worldModel = glm::mat4(1.0f);

    glm::ivec2 resolution = glm::ivec2(window.getWidth(), window.getHeight());

    for (auto& object : objectsCache) {
        auto transformComponent = object->getComponent<Transform>();
        auto modelComponent = object->getComponent<ModelComponent>();
        glm::mat4 model = glm::translate(
            worldModel, transformComponent->position);

        if (!modelComponent->modelHandle.isValid()) {
            continue;
        }
        auto& objModel = resourceManager->require(modelComponent->modelHandle);

        auto& objMaterial = resourceManager->require(objModel.material);
        auto geomShaderHandle = objMaterial.getShader();
        auto& geomShader = resourceManager->require(geomShaderHandle);

        geomShader.use();

        globalMaterialBuffer.bind();
        renderer->bindClusterData();

        geomShader.setUniform1f("u_Time", time);
        geomShader.setUniform1f("u_DeltaTime", deltaTime);
        geomShader.setUniform1i("u_Frame", currentFrame);

        geomShader.setUniform2i("u_Resolution", resolution);
        geomShader.setUniform2f("u_TexelSize",
            glm::vec2(1.0f / resolution.x, 1.0f / resolution.y));
        
        geomShader.setUniform3f("u_CameraPosition", camera->pos);
        geomShader.setUniform3f("u_CameraDirection", camera->front);

        geomShader.setUniform4fv("u_View", viewMat);
        geomShader.setUniform4fv("u_Projection", proj);
        geomShader.setUniform4fv("u_InvView", glm::inverse(viewMat));
        geomShader.setUniform4fv("u_InvProjection", glm::inverse(proj));

        geomShader.setUniform1f("u_ZNear", camera->zNear);
        geomShader.setUniform1f("u_ZFar", camera->zFar);

        geomShader.setUniform4fv("u_Model", model);
        geomShader.setUniform4fv("u_InvModel", glm::inverse(model));
        
        objModel.draw();
    }

    gBuffer->unbind();

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    lightingShader.use();

    gBuffer->bindBuffers();
    lightingShader.setUniform1i("u_gPosition", 0);
    lightingShader.setUniform1i("u_gNormal", 1);
    lightingShader.setUniform1i("u_gAlbedoSpec", 2);

    lightingShader.setUniform1f("u_Time", time);
    lightingShader.setUniform1f("u_DeltaTime", deltaTime);
    lightingShader.setUniform1i("u_Frame", currentFrame);

    lightingShader.setUniform2i("u_Resolution", resolution);
    lightingShader.setUniform2f("u_TexelSize",
        glm::vec2(1.0f / resolution.x, 1.0f / resolution.y));
    
    lightingShader.setUniform3f("u_CameraPosition", camera->pos);
    lightingShader.setUniform3f("u_CameraDirection", camera->front);

    lightingShader.setUniform4fv("u_View", viewMat);
    lightingShader.setUniform4fv("u_Projection", proj);
    lightingShader.setUniform4fv("u_InvView", glm::inverse(viewMat));
    lightingShader.setUniform4fv("u_InvProjection", glm::inverse(proj));

    lightingShader.setUniform1f("u_ZNear", camera->zNear);
    lightingShader.setUniform1f("u_ZFar", camera->zFar);
    lightingShader.setUniform1ui("u_DrawMode", drawMode);
    lightingShader.setUniform3ui(
        "u_GridSize", renderer->getClusterGrid());

    globalMaterialBuffer.bind();
    renderer->bindClusterData();

    renderQuad();
}

void RenderingSystem::update() {
    // this->render();
}
