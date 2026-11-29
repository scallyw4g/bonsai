// callsite
// src/engine/editor.h:183:0

// def (string_and_value_tables)
// external/bonsai_stdlib/src/poof_functions.h:2233:0
link_internal b32
IsValid(shape_axis Value)
{
  b32 Result = False;
  switch (Value)
  {
            case ShapeAxis_Minor:

        case ShapeAxis_Middle:

        case ShapeAxis_Major:

        case ShapeAxis_PosX:

        case ShapeAxis_NegX:

        case ShapeAxis_PosY:

        case ShapeAxis_NegY:

        case ShapeAxis_PosZ:

        case ShapeAxis_NegZ:

        case ShapeAxis_Count:


    {
      Result = True;
    }
  }
  return Result;
}




link_internal counted_string
ToStringPrefixless(shape_axis Type)
{
  cs Result = {};
  if (IsValid(Type))
  {
    switch (Type)
    {
                  case ShapeAxis_Minor: { Result = CSz("Minor"); } break;

            case ShapeAxis_Middle: { Result = CSz("Middle"); } break;

            case ShapeAxis_Major: { Result = CSz("Major"); } break;

            case ShapeAxis_PosX: { Result = CSz("PosX"); } break;

            case ShapeAxis_NegX: { Result = CSz("NegX"); } break;

            case ShapeAxis_PosY: { Result = CSz("PosY"); } break;

            case ShapeAxis_NegY: { Result = CSz("NegY"); } break;

            case ShapeAxis_PosZ: { Result = CSz("PosZ"); } break;

            case ShapeAxis_NegZ: { Result = CSz("NegZ"); } break;

            case ShapeAxis_Count: { Result = CSz("Count"); } break;



      
    }
  }
  else
  {
    Result = CSz("(CORRUPT ENUM VALUE)");
  }
  /* if (Result.Start == 0) { Info("Could not convert value(%d) to (enum_t.name)", Type); } */
  return Result;
}

link_internal counted_string
ToString(shape_axis Type)
{
  Assert(IsValid(Type));

  counted_string Result = {};
  switch (Type)
  {
            case ShapeAxis_Minor: { Result = CSz("ShapeAxis_Minor"); } break;

        case ShapeAxis_Middle: { Result = CSz("ShapeAxis_Middle"); } break;

        case ShapeAxis_Major: { Result = CSz("ShapeAxis_Major"); } break;

        case ShapeAxis_PosX: { Result = CSz("ShapeAxis_PosX"); } break;

        case ShapeAxis_NegX: { Result = CSz("ShapeAxis_NegX"); } break;

        case ShapeAxis_PosY: { Result = CSz("ShapeAxis_PosY"); } break;

        case ShapeAxis_NegY: { Result = CSz("ShapeAxis_NegY"); } break;

        case ShapeAxis_PosZ: { Result = CSz("ShapeAxis_PosZ"); } break;

        case ShapeAxis_NegZ: { Result = CSz("ShapeAxis_NegZ"); } break;

        case ShapeAxis_Count: { Result = CSz("ShapeAxis_Count"); } break;



    
  }
  /* if (Result.Start == 0) { Info("Could not convert value(%d) to (enum_t.name)", Type); } */
  return Result;
}

link_internal shape_axis
ShapeAxis(counted_string S)
{
  shape_axis Result = {};

    if (StringsMatch(S, CSz("ShapeAxis_Minor"))) { return ShapeAxis_Minor; }
  if (StringsMatch(S, CSz("ShapeAxis_Middle"))) { return ShapeAxis_Middle; }
  if (StringsMatch(S, CSz("ShapeAxis_Major"))) { return ShapeAxis_Major; }
  if (StringsMatch(S, CSz("ShapeAxis_PosX"))) { return ShapeAxis_PosX; }
  if (StringsMatch(S, CSz("ShapeAxis_NegX"))) { return ShapeAxis_NegX; }
  if (StringsMatch(S, CSz("ShapeAxis_PosY"))) { return ShapeAxis_PosY; }
  if (StringsMatch(S, CSz("ShapeAxis_NegY"))) { return ShapeAxis_NegY; }
  if (StringsMatch(S, CSz("ShapeAxis_PosZ"))) { return ShapeAxis_PosZ; }
  if (StringsMatch(S, CSz("ShapeAxis_NegZ"))) { return ShapeAxis_NegZ; }
  if (StringsMatch(S, CSz("ShapeAxis_Count"))) { return ShapeAxis_Count; }


  return Result;
}


