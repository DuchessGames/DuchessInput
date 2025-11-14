
#include "DSInputTags.h"

namespace DSInputTags
{
	// @formatter:off
	/** Input action Tags **/
	/* UI */
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI,						"InputAction.UI",					"Root tag for UI input actions")
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_MainMenu,		"InputAction.UI.MainMenu",			"Open or close the main menu");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_Confirm,		"InputAction.UI.Confirm",			"Confirm or accept an action in UI");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_Cancel,			"InputAction.UI.Cancel",			"Cancel or go back in UI");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_Pause,			"InputAction.UI.Pause",				"Pause the game and open pause menu");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_Navigate,		"InputAction.UI.Navigate",			"General navigation inside UI menus");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_TabLeft,		"InputAction.UI.TabLeft",			"Switch tab to the left in UI");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_TabRight,		"InputAction.UI.TabRight",			"Switch tab to the right in UI");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_Scroll,			"InputAction.UI.Scroll",			"Scroll lists or other UI content");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_ContextMenu,	"InputAction.UI.ContextMenu",		"Open a context menu (e.g., right-click)");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_UI_Hotbar,			"InputAction.UI.Hotbar",			"Select or use an item from the hotbar/quick slots");

	/* Character */
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character,									"InputAction.Character",						"Root tag for character input actions")
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Move,						"InputAction.Character.Move",					"General movement action for character");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Move_Keyboard,			"InputAction.Character.Move.Keyboard",			"Character movement using keyboard input");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Move_Gamepad,			"InputAction.Character.Move.Gamepad",			"Character movement using gamepad input");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Look,						"InputAction.Character.Look",					"General look/aim action for character");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Look_Mouse,				"InputAction.Character.Look.Mouse",				"Character look using mouse input");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Look_Gamepad,			"InputAction.Character.Look.Gamepad",			"Character look using gamepad input");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Jump,						"InputAction.Character.Jump",					"Character jump action");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Crouch,						"InputAction.Character.Crouch",					"Character crouch action");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Sprint,						"InputAction.Character.Sprint",					"Character sprint action");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Walk,						"InputAction.Character.Walk",					"Character walk action");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Interact,					"InputAction.Character.Interact",				"Interact with objects or environment");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Reload,						"InputAction.Character.Reload",					"Reload weapon or usable item");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_OpenInventory,				"InputAction.Character.OpenInventory",			"Open or close the inventory");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Characte_OpenMap,						"InputAction.Character.OpenMap",				"Open or close the world map");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Combat,						"InputAction.Character.Combat",					"General combat-related actions");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Combat_Attack,			"InputAction.Character.Combat.Attack",			"Perform a basic attack");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Combat_Block,			"InputAction.Character.Combat.Block",			"Block incoming attacks");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Combat_Aim,				"InputAction.Character.Combat.Aim",				"Aim weapon or ability");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Combat_SwitchWeapon,		"InputAction.Character.Combat.SwitchWeapon",	"Switch or cycle weapons");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Combat_HeavyAttack,		"InputAction.Character.Combat.HeavyAttack",		"Perform a charged or heavy attack");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Combat_SecondaryFire,	"InputAction.Character.Combat.SecondaryFire",	"Use secondary fire or alternate attack mode");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Character_Combat_ThrowGrenade,		"InputAction.Character.Combat.ThrowGrenade",	"Throw a grenade or throwable");
	
	/* Vehicle */
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle,									"InputAction.Vehicle",							"Root tag for vehicle input actions");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Move,						"InputAction.Vehicle.Move",						"General vehicle movement actions");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Move_Keyboard,			"InputAction.Vehicle.Move.Keyboard",			"Vehicle movement using keyboard input");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Move_Gamepad,			"InputAction.Vehicle.Move.Gamepad",				"Vehicle movement using gamepad input");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Look,						"InputAction.Vehicle.Look",						"General vehicle look/camera actions");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Look_Mouse,			"InputAction.Vehicle.Look.Mouse",				"Vehicle look using mouse input");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Look_Gamepad,			"InputAction.Vehicle.Look.Gamepad",				"Vehicle look using gamepad input");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Acceleration,				"InputAction.Vehicle.Acceleration",				"Accelerate the vehicle");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Brake,						"InputAction.Vehicle.Brake",					"Brake or reverse the vehicle");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_ShiftUp,					"InputAction.Vehicle.ShiftUp",					"Shift up the vehicle gear");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_ShiftDown,					"InputAction.Vehicle.ShiftDown",				"Shift down the vehicle gear");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Boost,						"InputAction.Vehicle.Boost",					"Activate vehicle boost");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Handbrake,					"InputAction.Vehicle.Handbrake",				"Use vehicle handbrake");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Horn,						"InputAction.Vehicle.Horn",						"Activate vehicle horn");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Headlights,				"InputAction.Vehicle.Headlights",				"Toggle vehicle headlights on/off");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Wipers,					"InputAction.Vehicle.Wipers",					"Toggle vehicle windshield wipers");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Vehicle_Exit,						"InputAction.Vehicle.Exit",						"Exit the vehicle");
	
	/* Camera */
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Camera,						"InputAction.Camera",					"Root tag for camera input actions");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Camera_ZoomIn,			"InputAction.Camera.ZoomIn",			"Zoom the camera in");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Camera_ZoomOut,		"InputAction.Camera.ZoomOut",			"Zoom the camera out");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Camera_Switch,			"InputAction.Camera.Switch",			"Switch between camera perspectives");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Camera_Reset,			"InputAction.Camera.Reset",				"Reset camera to its default position or orientation");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Camera_FreeLook,		"InputAction.Camera.FreeLook",			"Temporarily decouple camera to freely look around");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Camera_Pan,			"InputAction.Camera.Pan",				"Pan the camera (e.g., RTS/strategy controls)");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputAction_Camera_PhotoMode,		"InputAction.Camera.PhotoMode",			"Enter or toggle the photo mode for capturing screenshots");
	
	/** Input Mapping Tags **/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputMapping_UI,							"InputMapping.UI",						"Input mapping group for UI actions");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputMapping_Character,					"InputMapping.Character",				"Input mapping group for character actions");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputMapping_Vehicle,					"InputMapping.Vehicle",					"Input mapping group for vehicle actions");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputMapping_Camera,						"InputMapping.Camera",					"Input mapping group for camera actions");
	// @formatter:on
}
