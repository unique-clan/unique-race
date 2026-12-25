#include "snapping_flag.h"

CSnappingFlag::CSnappingFlag(IServer *pServer)
{
	m_pServer = pServer;
}

CSnappingFlag::~CSnappingFlag()
{
	if(m_SnapId.has_value())
		m_pServer->SnapFreeId(m_SnapId.value());
}

void CSnappingFlag::Snap()
{
	if(!m_SnapId.has_value())
	{
		m_SnapId = m_pServer->SnapNewId();
		if(!m_SnapId.has_value())
			return;
	}
	CNetObj_Flag Flag = {};
	Flag.m_X = (int)m_Pos.x;
	Flag.m_Y = (int)m_Pos.y;
	Flag.m_Team = TEAM_RED;
	if(!m_pServer->SnapNewItem(NETOBJTYPE_FLAG, m_SnapId.value(), &Flag, sizeof(Flag)))
		return;
}
