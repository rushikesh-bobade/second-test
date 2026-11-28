
var
  n, i, x: integer;
  evenCount, oddCount: integer;
  evenIndex, oddIndex: integer;

begin
  readln(n);

  evenCount := 0;
  oddCount := 0;

  for i := 1 to n do
  begin
    read(x);

    if x mod 2 = 0 then
    begin
      evenCount := evenCount + 1;
      evenIndex := i;
    end
    else
    begin
      oddCount := oddCount + 1;
      oddIndex := i;
    end;
  end;

  if evenCount = 1 then
    writeln(evenIndex)
  else
    writeln(oddIndex);
end.
