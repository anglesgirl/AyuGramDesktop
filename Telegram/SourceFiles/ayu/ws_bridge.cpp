// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "ayu/ws_bridge.h"

#include "ayu/ayu_settings.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "mtproto/mtproto_proxy_data.h"
#include "storage/localstorage.h"

extern "C" {
int StartProxy(const char *host, int port, const char *dcIps,
	const char *secret, int verbose);
int StopProxy();
void SetPoolSize(int size);
void SetCfProxyConfig(int enabled, int priority, const char *userDomain);
void SetFixedIpRange(const char *range);
char *GetSecretWithPrefix();
void FreeString(char *p);
} // extern "C"

namespace AyuWsBridge {
namespace {

constexpr auto kPort = 1443;
bool Running = false;

} // namespace

void Stop() {
	if (Running) {
		StopProxy();
		Running = false;
	}
}

void ApplyFromSettings() {
	const auto &settings = AyuSettings::getInstance();
	if (!settings.wsBridgeEnabled()) {
		Stop();
		return;
	}
	Stop();
	SetPoolSize(4);
	SetCfProxyConfig(
		settings.wsBridgeCfEnabled() ? 1 : 0,
		0,
		settings.wsBridgeCustomDomain().toUtf8().constData());
	SetFixedIpRange(
		settings.wsBridgeFixedIpRange().toUtf8().constData());
	const auto result = StartProxy("127.0.0.1", kPort, "", "", 0);
	if (result != 0) {
		return;
	}
	Running = true;
	auto secret = QString();
	if (const auto raw = GetSecretWithPrefix()) {
		secret = QString::fromUtf8(raw);
		FreeString(raw);
	}
	auto proxy = MTP::ProxyData();
	proxy.type = MTP::ProxyData::Type::Mtproto;
	proxy.host = u"127.0.0.1"_q;
	proxy.port = kPort;
	proxy.password = secret;
	auto &proxySettings = Core::App().settings().proxy();
	if (proxySettings.indexInList(proxy) < 0) {
		proxySettings.addToList(proxy);
	}
	Core::App().setCurrentProxy(
		proxy,
		MTP::ProxyData::Settings::Enabled);
	Local::writeSettings();
}

} // namespace AyuWsBridge
