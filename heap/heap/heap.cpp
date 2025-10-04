#include <vector>

#include <iostream>


//int main()
//{
//	std::vector<int> nums = { 6,5,4,3,2,1 };
//	for (int i = (nums.size() - 1 - 1) / 2; i >= 0; i--)
//	{
//		Ajustdown(nums, i);
//	}
//	for (auto& it : nums)
//	{
//		std::cout << it << std::endl;
//	}
//}

//构造优先级队列
template<class T>
struct Less
{
	bool operator()(T& x, T& y)
	{
		return x < y;
	}
};
template<class T>
struct Greater
{
	bool operator()(T& x, T& y)
	{
		return x > y;
	}
};
template<class T,class container=std::vector<T>,class compare=Less<T>>
class Priority_queue
{
private:
	//封装两个算法：向上调整和向下调整算法
	//向下调整算法：用于将一组数据调整为堆，或者用于删除堆中元素
	void Ajustdown(int parent)
	{
		//向下调整
		//首先将比较得出子结点较小值（调整小堆）,默认左边为较小值
		int child = parent * 2 + 1;
		if (child + 1 < _con.size() && _con[child] > _con[child + 1])
		{
			//要确保右结点是存在的，才能比较
			++child;//不管是哪个大，child结点就是最大结点
		}
		while (child < _con.size())
		{
			//然后和父节点进行比较，如果父节点大于较小值结点，那么就需要进行交换,并且往下继续调整
			if (_com(_con[parent], _con[child]))//小堆，谁大向下调整
			{
				std::swap(_con[parent], _con[child]);
				parent = child;
				child = parent * 2 + 1;
			}
			else
			{
				break;
			}
		}
	}
	//向上调整算法，用于尾插一个结点，然后向上调整成堆
	void Ajustup(int child)
	{
		//记录一下插入结点的父节点位置
		int parent = (child - 1) / 2;
		//如果插入完后堆的性质发生变化，需要从插入结点的双亲结点以上进行调整,需要将该新结点往上调整，顺着它的双亲走就可以，因为只有它这个地方发生了改变。
		//小堆：只需要将该结点与父节点进行比较，如果小于父节点就进行交换
		while (child > 0)
		{
			if (_com(_con[child], _con[parent]))
			{
				std::swap(_con[child], _con[parent]);
				//交换完后要继续顺着该双亲往上调整
				child = parent;
				parent = (child - 1) / 2;
			}
			else
			{
				break;
			}
		}
	}
public:
	Priority_queue() {};
	void Push(const T& val)
	{
		//插入完后要进行向上调整
		_con.push_back(val);
		Ajustup(_con.size() - 1);
	}
	void Pop()
	{
		//移除堆顶元素。先与最后一个交换
		std::swap(_con[0], _con[_con.size() - 1]);
		//交换完后，从堆顶开始往下进行调整
		_con.pop_back();
		Ajustdown(0);
	}
	T& Top()
	{
		return _con[0];
	}
private:
	//内部封装的也是一个容器，用来适配
	container _con;
	//并且封装了用来判断是大堆还是小堆的仿函数
	compare _com;
};
//int main()
//{
//	//构建小根堆
//	Priority_queue<int, std::vector<int>> mypq;
//	mypq.Push(6);
//	mypq.Push(5);
//	mypq.Push(4);
//	mypq.Push(3);
//	mypq.Push(2);
//	mypq.Push(1);
//	std::cout << mypq.Top();
//}
#include <queue>
class MyStack {
public:
	MyStack() {
	}

	void push(int x)
	{
		//入栈：往非空队列中插入数据
		q1.push(x);
	}

	int pop()
	{
		//出栈：首先将非空队列中n-1个元素导入到空队列中，然后将最后一个元素出队列
		while(q1.size()-1>0)
		{
			q2.push(q1.front());
			q1.pop();
		}
		//保存最后一个元素
		int t = q1.back();
		//然后将最后一个元素出队列
		q1.pop();
		//现在q1变成空队列，q2变成非空队列了，将两个队列交换一下
		std::swap(q1, q2);
		return t;
	}

	int top() {
		//获取栈顶元素也就是q1队列的最后一个元素
		return q1.back();
	}

	bool empty()
	{
		return q1.size() == 0;
	}
private:
	std::queue<int> q1;//表示非空队列
	std::queue<int> q2;//表示空队列
};
int main()
{
	MyStack s;
	s.push(1);
	s.push(2);
	s.push(3);
	std::cout << s.pop() << std::endl;
	std::cout << s.pop() << std::endl;
	std::cout << s.pop() << std::endl;

}