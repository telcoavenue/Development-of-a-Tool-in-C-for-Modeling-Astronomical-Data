function [  ] = FuncXY(  )
X=load('C:\Documents and Settings\Constantinos\My Documents\Downloads\xVal.txt');
Y=load('C:\Documents and Settings\Constantinos\My Documents\Downloads\yDB.txt');
x=log10(X);
y=log10(Y);
plot(x,y,'-m')
end

