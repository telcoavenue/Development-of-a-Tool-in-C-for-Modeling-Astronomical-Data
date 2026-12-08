function [  ] = X2M(  )
x=load('x2.txt');
X=log10(x);
plot(1:44,X,'-o')
end

