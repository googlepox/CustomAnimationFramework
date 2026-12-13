#include "obse/PluginAPI.h"
#include "obse/CommandTable.h"

#include "EditorIDMapper/EditorIDMapperAPI.h"

#if OBLIVION
#include "obse/GameAPI.h"
#else
#include "obse_editor/EditorAPI.h"
#endif

#include "obse/ParamInfos.h"
#include "obse/Script.h"
#include "obse/GameObjects.h"
#include <string>
#include <Hooks.h>
#include <Hooks.h>
#include <Conditions.h>
#include <Config.h>

IDebugLog		gLog("CustomAnimationFramework.log");

PluginHandle				g_pluginHandle = kPluginHandle_Invalid;

OBSEMessagingInterface* g_msg;

void UnifiedMessageHandler(OBSEMessagingInterface::Message* msg)
{
	EditorIDMapper::MessageHandler(msg);
}

void MessageHandler(OBSEMessagingInterface::Message* msg)
{
	switch (msg->type)
	{
	case OBSEMessagingInterface::kMessage_GameInitialized:
		Install();
	default:
		break;
	}
}

extern "C" {

	bool OBSEPlugin_Query(const OBSEInterface* obse, PluginInfo* info)
	{

		// fill out the info structure
		info->infoVersion = PluginInfo::kInfoVersion;
		info->name = "CustomAnimationFramework";
		info->version = 1;

		// version checks
		if (!obse->isEditor)
		{
			if (obse->obseVersion < OBSE_VERSION_INTEGER)
			{
				_ERROR("OBSE version too old (got %u expected at least %u)", obse->obseVersion, OBSE_VERSION_INTEGER);
				return false;
			}

#if OBLIVION
			if (obse->oblivionVersion != OBLIVION_VERSION)
			{
				_ERROR("incorrect Oblivion version (got %08X need %08X)", obse->oblivionVersion, OBLIVION_VERSION);
				return false;
			}
#endif
		}
		else
		{
			// no version checks needed for editor
		}

		// version checks pass

		return true;
	}

#include <windows.h>
#include <string>


	bool OBSEPlugin_Load(const OBSEInterface* obse)
	{

		g_pluginHandle = obse->GetPluginHandle();

		OBSEMessagingInterface* msgIntfc = (OBSEMessagingInterface*)obse->QueryInterface(kInterface_Messaging);
		msgIntfc->RegisterListener(g_pluginHandle, "OBSE", MessageHandler);
		g_msg = msgIntfc;

		g_scriptInterface = (OBSEScriptInterface*)obse->QueryInterface(kInterface_Script);
		g_mainThreadId = GetCurrentThreadId();

		RegisterConditions();
		LoadCAFInis();

		EditorIDMapper::Init(g_msg, g_pluginHandle);
		g_msg->RegisterListener(g_pluginHandle, nullptr, UnifiedMessageHandler);
		
		return true;
	}

};