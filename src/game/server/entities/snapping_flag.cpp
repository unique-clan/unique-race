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
	if(!m_pServer->SnapNewItem(NETOBJTYPE_FLAG, m_SnapId.value(), m_pFlag, sizeof(CNetObj_Flag)))
		return;
	if(!m_pFlag)
		return;
	m_pFlag->m_X = (int)m_Pos.x;
	m_pFlag->m_Y = (int)m_Pos.y;
	m_pFlag->m_Team = TEAM_RED;
}
