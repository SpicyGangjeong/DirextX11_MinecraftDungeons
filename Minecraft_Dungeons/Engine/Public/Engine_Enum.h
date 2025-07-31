#pragma once

NS_BEGIN(Engine)

enum class WINMODE { FULL, WIN, END };
enum class PROTOTYPE { GAMEOBJECT, COMPONENT };
enum class STATE { RIGHT, UP, LOOK, POSITION, END };
enum class RENDER { PRIORITY, NONBLEND, BLEND, UI, END };
enum class TEXTURE { PLANE, CUBE, END };
enum class RAY { LOCAL, WORLD, END };


enum class SD_CHANNEL_GROUP {
	BGM,
	ENVIRONMENT,
	EFFECT,
	VOICE,
	JINGLE,
	FOOT_STEP,
	END
};

enum class SD_KIND {
	FIRST,
	END
};
NS_END