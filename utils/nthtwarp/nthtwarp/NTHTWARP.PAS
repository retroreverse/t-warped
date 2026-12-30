{ NTHTWARP.PAS: the external half of T-Warped's nightly cleanup (NTHTWARP.EXE 2.0h).

  Merges the sector map T-Warped wrote (NTHSEC.D8A) into TradeWars' own sector
  file (HVSTWSEC.D8A), by way of NTHSEC2.D8A.

  The names are ours. }
{$A-,B+,F+,I+,R-,S+,V-}
{$M 9000,180000,180000}
program NthTwarp;

uses Crt;

type
  BeaconText = array[1..41] of Char;

  Sector = record                    { 87 bytes; the file has 91 }
    Number: Integer;
    Other1: array[1..2] of Byte;
    Beacon: BeaconText;
    Warp: array[1..6] of Integer;
    Port: Integer;
    NavHaz: Byte;
    Fighters: LongInt;
    Owner: Integer;
    Other2: array[1..21] of Byte;
  end;

  Config = record                    { HVSTW.CFG, 153 bytes }
    Unknown1: Integer;
    Sectors: Integer;
    Unknown2: array[1..74] of Byte;
    StarDock: Integer;
    Unknown3: array[1..73] of Byte;
  end;

const
  MaxLimit: LongInt = 4500000;
  MinLimit: LongInt = -4500000;
  Unused1: Integer = -1536;
  Unused2: Integer = -536;
  Unused3: Integer = -535;
  Unused4: Integer = -534;
  Unused5: Integer = -533;
  Unused6: Integer = -532;
  Unused7: Integer = -531;
  FedOwner: Integer = -530;
  Unused8: Integer = -529;
  Unused9: Integer = -536;
  Unused10: Integer = -536;

var
  Number: Integer;
  I: Integer;
  Enforced: Integer;
  X, Y: Integer;
  X2, Y2: Integer;
  DX, DY: Integer;
  X3, Y3: Integer;
  NewFile: file;
  OldFile: file;
  MergedFile: file;
  Settings: Config;
  Log: Text;
  NewSector: Sector;
  OldSector: Sector;
  Same: Integer;
  FedLaw: string;
  Star: string;

function FileExists(Name: string): Boolean;
var
  F: file;
begin
  Randomize;
  {$I-}
  Assign(F, Name);
  Reset(F, 1);
  Number := IOResult;
  if Number = 0 then
    FileExists := True
  else
    FileExists := False;
  Close(F);
  Number := IOResult;
  {$I+}
end;

begin
  Assign(Log, 'NthTwarp.log');
  Append(Log);
  X := 40;
  Y := 10;
  X2 := 40;
  Y2 := 9;
  X3 := 40;
  Y3 := 8;
  DX := 1;
  DY := 1;
  FedLaw := 'FedSpace Fedlaw Enforced.';
  Star := '-=<*>=-';
  TextBackground(0);
  ClrScr;
  TextColor(9);
  GotoXY(20, 1);
  WriteLn(Log, 'STARTING EXTERNAL PORTION (the EXE)');
  WriteLn('NthTwarp External Portion Version 2.0h');
  if FileExists('HVSTW.CFG') then
  begin
    WriteLn(Log, 'Fetching HVSTW.CFG');
    Assign(NewFile, 'HVSTW.CFG');
    Reset(NewFile, 153);
    BlockRead(NewFile, Settings, 1);
    Close(NewFile);
  end
  else
    WriteLn(Log, 'HVSTW.CFG not found! (this is bad)');
  WriteLn(Log, 'About to stream the Sector maps together');
  if FileExists('NTHSEC.D8A') and FileExists('HVSTWSEC.D8A') then
  begin
    Assign(NewFile, 'NTHSEC.D8A');
    Assign(OldFile, 'HVSTWSEC.D8A');
    Assign(MergedFile, 'NTHSEC2.D8A');
    Reset(NewFile, 91);
    Reset(OldFile, 91);
    Rewrite(MergedFile, 91);
    Number := 0;
    WriteLn(Log, 'All set, now process');
    repeat
      if Number mod 10 = 5 then
      begin
        Y2 := Y3;
        X2 := X3;
        X3 := X;
        Y3 := Y;
        X := X + DX;
        Y := Y + DY;
        if (X > 68) or (X < 2) then
          DX := -DX;
        if (Y < 4) or (Y > 23) then
          DY := -DY;
        GotoXY(X3, Y3);
        TextColor(1);
        Write('T-Warped!');
        GotoXY(X2, Y2);
        TextColor(8);
        Write('T-Warped!');
        GotoXY(X, Y);
        TextColor(9);
        Write('T-Warped!');
      end;
      BlockRead(NewFile, NewSector, 1);
      BlockRead(OldFile, OldSector, 1);
      for I := 1 to 6 do
        if NewSector.Warp[I] <> OldSector.Warp[I] then
          OldSector.Warp[I] := NewSector.Warp[I];
      if OldSector.Owner = FedOwner then
      begin
        OldSector.Owner := 0;
        OldSector.Fighters := 0;
      end;
      if (NewSector.Owner = FedOwner) and (OldSector.Owner = 0) then
      begin
        OldSector.Owner := FedOwner;
        OldSector.Fighters := NewSector.Fighters;
      end;
      OldSector.Port := NewSector.Port;
      for I := 1 to 41 do
        OldSector.Beacon[I] := NewSector.Beacon[I];
      OldSector.Beacon[41] := #0;
      if (Number > 10) and (Number <> Settings.StarDock) then
      begin
        Enforced := 0;
        Same := 1;
        for I := 1 to Length(FedLaw) - 2 do
          if OldSector.Beacon[I] <> FedLaw[I] then
            Same := 0;
        if Same = 1 then
          Enforced := 1;
        Same := 1;
      end;
      BlockWrite(MergedFile, OldSector, 1);
      Inc(Number);
    until Number = Settings.Sectors;
    WriteLn(Log, 'All sector data merged.');
    Close(NewFile);
    Close(MergedFile);
    Close(OldFile);
    WriteLn(Log, 'Now moving new data to HVSTWSEC.D8A');
    Assign(NewFile, 'NTHSEC2.D8A');
    Assign(MergedFile, 'HVSTWSEC.D8A');
    Reset(NewFile, 91);
    Rewrite(MergedFile, 91);
    Number := 0;
    repeat
      if Number mod 10 = 5 then
      begin
        Y2 := Y3;
        X2 := X3;
        X3 := X;
        Y3 := Y;
        X := X + DX;
        Y := Y + DY;
        if (X > 68) or (X < 2) then
          DX := -DX;
        if (Y < 4) or (Y > 23) then
          DY := -DY;
        GotoXY(X3, Y3);
        TextColor(1);
        Write('T-Warped!');
        GotoXY(X2, Y2);
        TextColor(8);
        Write('T-Warped!');
        GotoXY(X, Y);
        TextColor(9);
        Write('T-Warped!');
      end;
      BlockRead(NewFile, NewSector, 1);
      BlockWrite(MergedFile, NewSector, 1);
      Inc(Number);
    until Number = Settings.Sectors;
    Close(MergedFile);
    Close(NewFile);
    GotoXY(20, 1);
    Write('NthTwarp External Portion Version 2.0h');
    WriteLn(' Finished.');
    WriteLn(Log, 'NTHTWARP.EXE finished work. All completed.');
  end;
  Close(Log);
end.
