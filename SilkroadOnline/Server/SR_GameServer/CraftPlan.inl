// Included in MakeStuff.cpp. Reserve actual slots without changing live inventory.
namespace
{
static bool CraftOutput(CGObjPC* pc,Plan& plan,MaterialSQL::Craft& craft,
                        const std::string& code,int quantity,BYTE option,bool separate)
{
    const RefObjItem* ref=FindRefItem(code);
    if (!ref || ref->ID<=0 || (ref->TypeID & 2) || (ref->TypeID & 0x1C)!=0x0C ||
        !InstanceItem_IsTypeID(ref->TypeID,3) || quantity<=0)
        return false;
    int limit=ref->MaxStack;
    if (limit<=0 || limit>65535)
        return false;
    if (!InstanceItem_IsTypeID(ref->TypeID,3,11,1) && !InstanceItem_IsTypeID(ref->TypeID,3,11,2))
        option=0;
    while (quantity>0)
    {
        int qty=quantity<limit ? quantity : limit;
        size_t oldSize=plan.size();
        if (separate || option)
        {
            int slot=13;
            for (;slot<pc->m_Inventory.m_nSize && slot<255;++slot)
            {
                if (pc->m_Inventory.GetItem(slot))
                    continue;
                size_t i=0;
                while (i<plan.size() && plan[i].slot!=slot)
                    ++i;
                if (i==plan.size())
                    break;
            }
            if (slot>=pc->m_Inventory.m_nSize || slot>=255)
                return false;
            Change c={slot,ref->ID,0,qty,0,0};
            plan.push_back(c);
        }
        else if (!PlanOutput(pc,plan,code,ref->ID,qty,limit))
            return false;
        if (plan.size()>oldSize && !plan.back().before)
            craft.options[plan.back().slot]=option;
        quantity-=qty;
    }
    return true;
}

static bool CraftElement(CGObjPC* pc,Plan& plan,MaterialSQL::Craft& craft,
                         DWORD element,int degree,int quantity)
{
    static const char* const names[]={"EARTH_","WATER_","FIRE_","WIND_"};
    if (element>=4 || degree<1 || degree>12 || quantity<0)
        return false;
    char code[64];
    if (FAILED(StringCchPrintfA(code,64,"ITEM_ETC_ARCHEMY_ELEMENT_%s%02d",names[element],degree)))
        return false;
    return !quantity || CraftOutput(pc,plan,craft,code,quantity,0,false);
}

static bool ReserveIngredient(CGObjPC* pc,Plan& plan,const std::string& code,DWORD need)
{
    if (!need || need>65535 || code.empty())
        return false;
    MakeStuffItems& items=GetItems(pc);
    for (size_t i=1;i<items.size();++i)
    {
        PC_MAKESTUFF_ENTRY* e=items[i];
        if (!e || e->dwSlot<13 || e->dwSlot>=(DWORD)pc->m_Inventory.m_nSize)
            return false;
        CGItem* item=pc->m_Inventory.GetItem(e->dwSlot);
        if (!item || (DWORD)item!=e->dw4 || !item->GetRecord())
            return false;
        if (!StrEqualNoCase(code.c_str(),item->GetCodeName()))
            continue;
        size_t j=0;
        while (j<plan.size() && plan[j].slot!=(int)e->dwSlot)
            ++j;
        if (j<plan.size())
        {
            if (plan[j].after<(int)need)
                continue;
            plan[j].after-=(int)need;
            return true;
        }
        Change c;
        if (!Snapshot(pc,e->dwSlot,0,c) || (DWORD)c.before!=e->dw8)
            return false;
        if (c.before<(int)need)
            continue;
        c.after=c.before-(int)need;
        plan.push_back(c);
        return true;
    }
    return false;
}
}

WORD CMakeStuff_ResolveEquip::Execute()
{
    DWORD needed=0;
    CGItem* item=(CGItem*)m_aEntry[0].dw4;
    DWORD slot=m_aEntry[0].dwSlot;
    if (!item || slot>=(DWORD)m_pPC->m_Inventory.m_nSize ||
        m_pPC->GetInventoryItem(slot)!=item || !item->GetRecord() || !item->GetRecord()->m_pRefObj)
        return MAKESTUFF_ERR_ITEM;
    if (!HasEnoughRondo(&needed) || !CheckRondo(needed))
        return MAKESTUFF_ERR_RONDO;
    ALCHEMY_RESOLVE_RESULT result;
    if (!CalcResult(&result))
        return 2;
    Plan plan;
    MaterialSQL::Craft craft;
    int degree=item->GetDegree();
    for (int i=0;i<2;++i)
        if (!CraftElement(m_pPC,plan,craft,result.adwElemA[i],degree,result.anCountA[i]) ||
            !CraftElement(m_pPC,plan,craft,result.adwElemB[i],degree,result.anCountB[i]))
            return MAKESTUFF_ERR_INVENTORY_FULL;
    for (int i=0;i<2 && i<result.nMatA;++i)
        if (!CraftOutput(m_pPC,plan,craft,result.astrMatA[i],1,result.abyMatA[i],false))
            return MAKESTUFF_ERR_INVENTORY_FULL;
    for (int i=0;i<2 && i<result.nMatB;++i)
        if (!CraftOutput(m_pPC,plan,craft,result.astrMatB[i],1,result.abyMatB[i],false))
            return MAKESTUFF_ERR_INVENTORY_FULL;
    if (!result.strGradeItem.empty() && !CraftOutput(m_pPC,plan,craft,result.strGradeItem,1,0,false))
        return MAKESTUFF_ERR_INVENTORY_FULL;
    if (plan.empty())
        return 2;
    DWORD left=needed;
    MakeStuffStacks& stacks=GetRondoStacks(m_pPC);
    Change c;
    for (size_t i=0;i<stacks.size() && left;++i)
    {
        const PC_MAKESTUFF_ENTRY& e=stacks[i];
        DWORD take=left<e.dw8 ? left : e.dw8;
        if (!take || !Snapshot(m_pPC,e.dwSlot,e.dw8-take,c) ||
            (DWORD)c.before!=e.dw8 || (DWORD)m_pPC->m_Inventory.GetItem(e.dwSlot)!=e.dw4)
            return MAKESTUFF_ERR_RONDO;
        plan.push_back(c);
        left-=take;
    }
    if (left || !Snapshot(m_pPC,slot,0,c))
        return MAKESTUFF_ERR_RONDO;
    plan.push_back(c);
    craft.equipment=slot;
    craft.durability=item->GetRecord()->Data;
    craft.plus=item->GetRecord()->OptLevel;
    craft.magic=item->GetRecord()->MagParamNum;
    AQ_ResolveMaterial* job=AQ_ResolveMaterial::Alloc();
    if (!job)
        return 2;
    return job->PostCraft(m_pPC,MATERIAL_EQUIP,slot,needed,0,craft,plan);
}

WORD CMakeStuff_Compound::Execute()
{
    MakeStuffItems& items=GetItems(m_pPC);
    if (items.empty() || !items[0] || items[0]->dwSlot>=(DWORD)m_pPC->m_Inventory.m_nSize)
        return MAKESTUFF_ERR_MATERIAL;
    DWORD slot=items[0]->dwSlot;
    CGItem* recipe=m_pPC->GetInventoryItem(slot);
    if (!recipe || (DWORD)recipe!=items[0]->dw4 || !recipe->GetRecord() || !GetRefItem(recipe))
        return MAKESTUFF_ERR_MATERIAL;
    Plan plan;
    MaterialSQL::Craft craft;
    for (int i=0;i<4;++i)
    {
        const char* name=CGItem::GetRefParamDesc(i,(CGObj*)recipe);
        if (!name || !ReserveIngredient(m_pPC,plan,name,GetItemParam(recipe,i)))
            return MAKESTUFF_ERR_MATERIAL;
    }
    Change c;
    if (!Snapshot(m_pPC,slot,recipe->GetStockCount()-1,c) || (DWORD)c.before!=items[0]->dw8)
        return MAKESTUFF_ERR_MATERIAL;
    plan.push_back(c);
    if (!HasEmptySlot())
        return MAKESTUFF_ERR_INVENTORY_FULL;
    std::string code=GetRefItem(recipe)->Params[4].Desc.c_str();
    const RefObjItem* ref=FindRefItem(code);
    if (!ref || code.empty())
        return 2;
    BYTE option=0;
    if (InstanceItem_IsTypeID(ref->TypeID,3,11,1) || InstanceItem_IsTypeID(ref->TypeID,3,11,2))
    {
        option=PickParamByte(ref);
        if (!option)
            return 2;
    }
    if (!CraftOutput(m_pPC,plan,craft,code,1,option,true))
        return MAKESTUFF_ERR_INVENTORY_FULL;
    BYTE destination=(BYTE)plan.back().slot;
    AQ_ResolveMaterial* job=AQ_ResolveMaterial::Alloc();
    if (!job)
        return 2;
    return job->PostCraft(m_pPC,MAKESTUFF_KIND_COMPOUND,slot,0,destination,craft,plan);
}
