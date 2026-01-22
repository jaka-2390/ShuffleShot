#pragma once

class SceneGame;

class SceneBase
{
public:
	SceneBase(void);
	virtual ~SceneBase(void);

	virtual bool Init(void);
	virtual void Update(void);
	virtual void Draw(void);
	virtual void Release(void);

protected:
	
private:

	
};