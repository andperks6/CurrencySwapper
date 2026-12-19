#include "Hooks/hooks.h"

#include "Barter/BarterHooks.h"
#include "Crime/CrimeHooks.h"
#include "Notification/NotificationHooks.h"
#include "Training/TrainingHooks.h"

namespace Hooks {
	bool Install() {
		SECTION_SEPARATOR;
		logger::INFO("Installing hooks..."sv);
		// VR: CommonLibVR's SKSE::Init has no trampoline option, so allocate here.
		constexpr size_t allocSize = Barter::allocSize + Crime::allocSize + Notifications::allocSize + Training::allocSize;
		logger::INFO("  >Allocating {} bytes."sv, allocSize);
		SKSE::AllocTrampoline(allocSize);

		bool success = true;
		success &= Barter::Install();
		success &= Crime::InstallCrimeHooks();
		success &= Notifications::Install();
		success &= Training::Install();
		return success;
	}
}