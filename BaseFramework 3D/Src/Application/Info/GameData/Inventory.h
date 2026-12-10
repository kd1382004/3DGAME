#pragma once

//持っているアイテム1種類分の情報
struct Inventory
{
	//アイテムの番号
	int m_ID = 0;
	//持っている数
	int m_num = 0;
	//アイテムの名前
	std::string m_name;

	//クイックスロットに入れる?
	bool m_itemBarFlg = true;
};
