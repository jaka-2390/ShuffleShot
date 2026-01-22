#pragma once

class SceneGame;

class GameBase
{
public:
	GameBase(void);
	virtual ~GameBase(void);

	virtual bool Init(SceneGame* parent);
	virtual void Update(void);
	virtual void Draw(void);
	virtual void Release(void);

protected:

private:


};