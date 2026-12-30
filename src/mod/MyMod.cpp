#include "mod/MyMod.h"

#include <filesystem>

#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace clange_me {

namespace {
// tulisan di layar saat tombol ditekan
void tampilkan(bool hidup) {
    pl::modmenu::DrawCommand teks;
    teks.type = pl::modmenu::DrawCommandType::Text;
    teks.x = 100.0f;
    teks.y = 200.0f;
    teks.size = 40.0f;
    teks.color = 0xFFFFFFFF;
    teks.text = hidup ? "REKAM: HIDUP" : "REKAM: MATI";
    pl::modmenu::submitDrawCommands("tes_rekam", {&teks, 1});
}
} // namespace

ClangeMeMod &ClangeMeMod::instance() {
    static ClangeMeMod instance;
    return instance;
}

ClangeMeMod::ClangeMeMod() : mSelf(*ll::mod::NativeMod::current()) {}

bool ClangeMeMod::load() {
    auto &self = getSelf();
    self.getLogger().debug("Loading...");

    std::error_code ec;
    std::filesystem::create_directories(self.getDataDir(), ec);
    if (ec) {
        self.getLogger().error("Failed to create data directory {}: {}", self.getDataDir().string(),
                               ec.message());
        return false;
    }

    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) {
        self.getLogger().error("Failed to create config directory {}: {}",
                               self.getConfigDir().string(), ec.message());
        return false;
    }

    mConfigFile.emplace();
    if (!mConfigFile->load()) {
        self.getLogger().warn("Failed to load typed config");
        return false;
    }
    mConfig = mConfigFile->value();

    self.getLogger().info("Loaded {} from {}", self.getName(), self.getModDir().string());
    return true;
}

bool ClangeMeMod::enable() {
    auto &self = getSelf();
    self.getLogger().debug("Enabling...");
    if (!mConfig.enabled) {
        self.getLogger().info("clange_me is disabled by config");
        return true;
    }

    self.getLogger().info("Config message: {}", mConfig.message);

    bool ok = pl::modmenu::ModuleBuilder("tes_rekam", "Tes Rekam")
                  .description("Percobaan tombol di layar")
                  .defaultEnabled(true)
                  .registerModule();

    ok = ok && pl::modmenu::ButtonBuilder("tes_tombol", "Tombol Rekam")
                   .moduleId("tes_rekam")
                   .label("REC")
                   .behavior(pl::modmenu::ButtonBehavior::Toggle)
                   .onEvent([](std::string_view, pl::modmenu::ButtonEvent event, float value) {
                       if (event == pl::modmenu::ButtonEvent::StateChanged) {
                           tampilkan(value > 0.5f);
                       }
                   })
                   .registerButton();

    if (!ok) {
        self.getLogger().error("Gagal membuat tombol");
    }
    return true;
}

bool ClangeMeMod::disable() {
    getSelf().getLogger().debug("Disabling...");
    pl::modmenu::unregisterButton("tes_tombol");
    pl::modmenu::unregisterModule("tes_rekam");
    return true;
}

bool ClangeMeMod::unload() {
    getSelf().getLogger().debug("Unloading...");
    // Release load-time resources here.
    mConfigFile.reset();
    return true;
}

} // namespace clange_me
