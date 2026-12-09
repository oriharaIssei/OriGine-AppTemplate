#include "__APP_NAME__Game.h"

#define ENGINE_INCLUDE
#define RESOURCE_DIRECTORY
#include <EngineInclude.h>

#include "globalVariables/GlobalVariables.h"
#include "input/InputManager.h"
#include "directX12/RenderTexture.h"
#include "scene/Scene.h"
#include "scene/SceneManager.h"

using namespace OriGine;

__APP_NAME__Game::__APP_NAME__Game()  = default;
__APP_NAME__Game::~__APP_NAME__Game() = default;

void __APP_NAME__Game::Initialize(const std::vector<std::string>& _commandLines) {
    variables_    = GlobalVariables::GetInstance();
    engine_       = Engine::GetInstance();
    sceneManager_ = std::make_unique<SceneManager>();

    variables_->LoadAllFile();
    engine_->Initialize();

    (void)_commandLines;

    RegisterUsingComponents();
    RegisterUsingSystems();

    ApplyWindowSettings();

    // 開始シーンは SerializedField(Settings/Scene/StartupSceneName)から読まれる
    auto* input = InputManager::GetInstance();
    sceneManager_->Initialize(input->GetKeyboard(), input->GetMouse(), input->GetGamePad());
}

void __APP_NAME__Game::Finalize() {
    sceneManager_->Finalize();
    sceneManager_.reset();
    engine_->Finalize();
}

void __APP_NAME__Game::Run() {
    while (!isEndRequest_) {
        if (engine_->ProcessMessage()) {
            isEndRequest_ = true;
            break;
        }

        engine_->BeginFrame();
        sceneManager_->Update();
        engine_->EndFrame();

        // シーンは自前の RenderTexture に描かれるので、バックバッファを束ねる前に Render する
        sceneManager_->Render();

        engine_->ScreenPreDraw();
        // RenderTexture をバックバッファへ転送して画面に出す
        sceneManager_->GetCurrentScene()->GetSceneView()->DrawTexture();
        engine_->ScreenPostDraw();
    }
}
